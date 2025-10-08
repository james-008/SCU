/* 
* Name: <Isaac Amedie> 
* Date: <10/8/24> (the day you have lab)
* Title: Lab3 - Part 2 TCP/IP Socket Programming 
* Description: This program makes a connection from a client to a server via a tcp connection. The client then requests for a file that is on the server side,
* and the server writes a copy of the file to the client side.
*/

//COEN 146L : Lab3, step 1: TCP client requesting a file transfer from the server.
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


//#define GNU_SOURCE

//#define _POSIX_C_SOURCE_202405L


#define BUF_SIZE 2048 //buffer size



int syscall_readWrite(int * sock, char* dst_filename)  {

	int dst_fd;
	void *buf;

	dst_fd = open(dst_filename, O_WRONLY | O_CREAT | O_TRUNC);	
	if (dst_fd < 0) { // open() error checking
		fprintf(stderr, "unable to open/create %s for writing: %i\n", dst_filename, errno);
		close(dst_fd);
		exit(0);
	}

	// read/write loop
	//
	buf = malloc((size_t)BUF_SIZE);   // allocate a buffer to store read data
	// reads up to BUF_SIZE bytes from src_filename
	int size;
	while(size = read(*sock, buf, sizeof(buf)) > 0 ){
		// writes bytes_read to dst_filename
		write(dst_fd, buf, sizeof(buf));
	}
	// closes sockfd file descriptor
	close(*sock);
	// closes dst_fd file descriptor
	close(dst_fd);
	// frees memory used for buf
	free(buf);
	exit(0);
}


int main(int argc, char *argv[]){
	//Get from the command line, server IP, src and dst files.
    if (argc != 5){
		printf ("Usage: %s <ip of server> <port #> <src_file> <dest_file>\n",argv[0]);
		exit(0);
    }  

    //Declare socket file descriptor and buffer
    int sockfd; 
    void* buf;
    buf = malloc((size_t)1024);  
    
    //Declare server address to iaccept
    struct sockaddr_in servAddr={};  
    memset(&servAddr,0,sizeof(servAddr));   
    

   //Declare host
   servAddr.sin_family = AF_INET;
   servAddr.sin_port = (uint16_t) atoi(argv[2]);
   servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
   
  
   //get hostname
    

    //Open a socket, if successful, returns
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("cannot create socket"); 
    return 0; 
    }
    

    //Set the server address to send using socket addressing structure
    int value;
    if(value = connect(sockfd, (struct sockaddr *) &servAddr, (socklen_t) (sizeof(servAddr))) != 0 ){
	    perror("cannot connect to socket");
	    return 0;
    }
    //Client sends the name of the file to retrieve from the server
   
    int n;

    buf = argv[3];
    n = write(sockfd, buf, sizeof(buf)-1);
    
    if (n < 0) 
	    perror("ERROR writing from socket");     

 
    //Client begins to write and read from the server
    syscall_readWrite(&sockfd, argv[4]); 
       
    return 0;
}
