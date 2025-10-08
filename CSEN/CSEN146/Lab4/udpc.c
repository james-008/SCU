/* 
* Name: <Isaac Amedie> 
* Date: <10/29/24>
* Title: Lab4 - Part 2 
* Description: This program established a udp connection from a client (peer) to a server (peer) where a client sends pckets of data
* to the server which the server writes and sends an ack.
*/
//COEN 146L : Lab4, step 2: UDP client (peer) that sends a file to a server (peer)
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

//Declare a Header structure that holds length of a packet
typedef struct {
    int len;
} Header;

//Declare a packet structure that holds data and header
typedef struct {
    Header header;
    char data[10];
} Packet;

//Printing received packet
void printPacket(Packet packet) {
    printf("Packet{ header: { len: %d }, data: \"", packet.header.len);
    //Write according to the number of characters in message
    fwrite(packet.data, (size_t)packet.header.len, 1, stdout);
    printf("\" }\n");
}

void clientSend(int sockfd, struct sockaddr *address, socklen_t *addrlen, Packet packet) {
	Packet recvpacket;
	ssize_t size;
    while (1) {	
        //send the packet
        printf("Client sending packet\n");

	
	if( size = sendto(sockfd, (void*) &packet, sizeof(packet), 0, address, *addrlen)== -1){
		perror("unable to send to socket"); 
		return; 
	}
	        
        //receive an ACK from the server
	if (size = recvfrom(sockfd, (void*) &recvpacket, (size_t) sizeof(recvpacket), 0, address, addrlen)== -1){
		perror("unable to send to socket"); 
		return; 
	}
     	        
        //print received packet
        printPacket(recvpacket);
        break;
    }
}

int main(int argc, char *argv[]) {
    //Get from the command line, server IP, Port and src file
    if (argc != 4) {
        printf("Usage: %s <ip> <port> <srcfile>\n", argv[0]);
        exit(0);
    }



    
    //Declare socket file descriptor.
    int sockfd; 

    //Open a UDP socket, if successful, returns a descriptor
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("cannot create socket"); 
    return 0; 
    }
	
    
    //Declare server address and get host to connect to
    struct sockaddr_in servAddr={};  
    
    //clear memory segment holding servAddr
    memset(&servAddr, 0, sizeof(servAddr));

    //Set the server address to send using socket addressing structure 
    servAddr.sin_port =(uint16_t) atoi(argv[2]);
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr =  inet_addr(argv[1]);

    //Open file given by argv[3]
    int fp=open(argv[3], O_RDWR);
    if(fp < 0){
    	perror("Failed to open file\n");
	    exit(1);
    }

    //send file contents to server
    socklen_t addr_len = sizeof(servAddr);
    Packet packet;    
    //Reads as much as space allocated for message
    while(read(fp, packet.data, sizeof(packet.data)) > 0){
	//Sets length according number of characters in message	    
    	packet.header.len=strlen(packet.data);
    	clientSend(sockfd, (struct sockaddr *)&servAddr, &addr_len, packet);
    }
    //sending zero-length packet (final) to server to end connection
    Packet final;
    final.header.len=0;
    clientSend(sockfd,(struct sockaddr *)&servAddr, &addr_len, final);

	//close file and socket
    close(fp);
    close(sockfd);
    return 0;
}
