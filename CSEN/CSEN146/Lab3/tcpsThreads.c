/* 
* Name: <Isaac Amedie> 
* Date: <10/8/24> (the day you have lab)
* Title: Lab3 - Part 3 TCP/IP Socket Programming 
* Description: This program makes a connection from a client to a server via a tcp connection. The client then requests for a file that is on the server side,
* and the server writes a copy of the file to the client side.
*/


//COEN 146L : Lab3, step 3: concurrent TCP server that accepts and responds to multiple client connection requests, each requesting a file transfer
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/mman.h> // mmap()
#include <pthread.h>
#include <time.h>


#define BUF_SIZE 2048 //buffer size

//Define the number of clients/threads that can be served
#define N 5
int threadCount = 0;
pthread_t clients[N]; //declaring N threads

//Declare socket and connection file descriptors.
int sockfd;
int connfd;


//Declare receiving and sending buffers of size 10 bytes
char buf[10];

//Declare server address to which to bind for receiving messages and client address to fill in sending address
struct sockaddr_in servAddr={};

struct sockaddr_in clientAddr={}; 


//System copy

int syscall_copy(char* src_filename, int * sock)  {
	int src_fd;
	void *buf;

	src_fd = open(src_filename, O_RDONLY);	// opens a file for reading
	if (src_fd < 0) { // open() error checking
		fprintf(stderr, "unable to open %s for reading: %i\n", src_filename, errno);
		close(src_fd);
		exit(0);
	}

	// read/write loop
	//
	buf = malloc((size_t)BUF_SIZE);   // allocate a buffer to store read data
	// reads up to BUF_SIZE bytes from src_filename
	int size;
	while(size = read(src_fd, buf, sizeof(buf)) > 0 ){
		// writes bytes_read to dst_filename
		write(*sock, buf, sizeof(buf));
	}
	close(src_fd);
	// frees memory used for buf
	free(buf);

	return 0;
}

//Connection handler for servicing client request for file transfer
void* connectionHandler(void* sock){
  	 //declate buffer holding the name of the file from client
	 void *buf;

	 buf = malloc((size_t)BUF_SIZE);
  	 //get the connection descriptor
   
   	//Connection established, server begins to read and write to the connecting client
   	printf("Connection Established with client IP: %s and Port: %d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));
   
   	//receive name of the file from the client	
	int n;

	n = read(*(int*)sock, buf, sizeof(buf)-1);
    	if (n < 0) 
	    perror("ERROR reading from socket");

	//open file and send to client
	syscall_copy((char*)buf, (int*) sock);

  	printf("File transfer complete\n");

	//close connection descriptor
	close(*(int*)sock);

	free(buf);   
   	return 0;
}

int main(int argc, char *argv[]){
 //Get from the command line, server IP, src and dst files.
 if (argc != 2){
	printf ("Usage: %s <port #> \n",argv[0]);
	exit(0);
 } 
  //Open a TCP socket, if successful, returns a descriptor
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("cannot create socket"); 
    return 0;
  }


 //Setup the server address to bind using socket addressing structure
 servAddr.sin_family = AF_INET;
 servAddr.sin_port = (uint16_t) atoi(argv[1]);
 servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

 //bind IP address and port for server endpoint socket
 int size;
 if (size = bind(sockfd,  (struct sockaddr*) &servAddr, (socklen_t) sizeof(servAddr)) != 0){
	 perror("error binding to socket");
	 return 0;
 }

 // Server listening to the socket endpoint, and can queue 5 client requests
 listen(sockfd, 5);
 printf("Server listening/waiting for client at port %s\n", argv[1]);

 int Addrsize = sizeof(clientAddr);


 while (threadCount < 5){
   //Server accepts the connection and call the connection handler
    if((connfd = accept(sockfd,  (struct sockaddr*) &clientAddr, (socklen_t*)&Addrsize)) == -1){
	 perror("error accepting connection");
	 return 0;
   } 
   
   if(pthread_create(&clients[threadCount], NULL, connectionHandler, (void*) &connfd) < 0){
      perror("Unable to create a thread");
      exit(0);
   }
   else 
      printf("Thread %d has been created to service client request\n",++threadCount);
 }
 for(int i = 0; i < threadCount; i++){
      pthread_join(clients[i], NULL);
 }
 //close socket descriptor
 close(sockfd);


 return 0;
}
