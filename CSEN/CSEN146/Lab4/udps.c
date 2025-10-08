/* 
* Name: <Isaac Amedie> 
* Date: <10/29/24>
* Title: Lab4 - Part 1 
* Description: This program established a udp connection from a client (peer) to a server (peer) where a client sends pckets of data
* to the server which the server writes and sends an ack.
*/
//COEN 146L : Lab4, step 1: UDP server (peer) that receives a file from a client (peer)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

//Declare a Header structure that holds length of a packet
typedef struct {
    int len;
} Header;

//Declare a packet structure that holds data and header
typedef struct {
    Header header;
    char data[10];
} Packet;

//Declare client address to fill in address of sender
struct sockaddr_in servAddr, clienAddr;

//Printing received packet
void printPacket(Packet packet) {
    printf("Packet{ header: { len: %d }, data: \"", packet.header.len);
    //Write according to the number of characters in message
    fwrite(packet.data, (size_t) packet.header.len, 1, stdout);
    printf("\" }\n");
}

//Server sending ACK to the client
void serverSend(int sockfd, const struct sockaddr *address, socklen_t addrlen) {
	ssize_t size;
    Packet packet;	
    //sending acknowledgement packet
    strcpy(packet.data, "Acknowled");
    //Reads the size allocated of the packet
    packet.header.len= sizeof(packet.data);
	
    //send packet
    if(size = sendto(sockfd, (void*) &packet, (size_t) sizeof(packet), 0, address, addrlen)== -1){
	    perror("unable to send to socket"); 
	    return; 
    }

    printf("\t Server sending %s \n", packet.data);
}

Packet serverReceive(int sockfd, struct sockaddr *address, socklen_t *addrlen) {
	ssize_t size;
	Packet packet;
    while (1) {
	packet.header.len=sizeof(packet.data);
        //recv packets from the client
	if (size = recvfrom(sockfd, (void*) &packet, (size_t) sizeof(packet), 0, address, addrlen) == -1){
		perror("unable to send to socket"); 
		return packet; 
	}
	// print received packet
        printPacket(packet);
        
        //send acknowldgement
	serverSend(sockfd, address, *addrlen);
        break;
    }
    return packet;
}


int main(int argc, char *argv[]) {
    //Get from the command line, server IP and dst file
    if (argc != 3) {
        printf("Usage: %s <port> <dstfile>\n", argv[0]);
        exit(0);
    }
    //Declare socket file descriptor.
    int sockfd; 

    //Open a UDP socket, if successful, returns a descriptor
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
	    perror("cannot create socket"); 
	    return 0;
    }

    //clear memory segment holding servAddr
    memset(&servAddr, 0, sizeof(servAddr));
    //clear memory segment holding clienAddr
    memset(&clienAddr, 0, sizeof(clienAddr));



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

    

    //open file given by argv[2], create if it does not exist
    int fp = open(argv[2], O_CREAT | O_RDWR, 0666);
    if(fp < 0){
	    perror("File failed to open\n");
	    exit(1);
    }
    // get file contents (as packets) from client
    Packet packet;
    socklen_t addr_len = sizeof(clienAddr);
    printf("Waiting for packets to come.....\n");
    do {
        packet = serverReceive(sockfd, (struct sockaddr *)&clienAddr, &addr_len); // Server receive call
	//Writes according the number of characters in packet
	write(fp, packet.data, (size_t) strlen(packet.data));
    } while (packet.header.len != 0);
    //close file and socket
    close(fp);
    close(sockfd);
    
    return 0;
}
