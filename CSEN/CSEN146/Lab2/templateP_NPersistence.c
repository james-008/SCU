/* 
* Name: Isaac Amedie 
* Date: 10/1/24 
* Title: Lab2 – Create a file that uses multithreading to make several txt files. Create a program to calculate that calculates the time it takes for 
* circuit and packet switching probablities. Create a program that calculates the RTT for persistent and non persistent packets. 
* Description: This program calculates the RTT for an object(s) in a non-persistent connection, as well as the RTT for objects in a parallel connection, persistent and non-persistent.
*/


//COEN 146L : Lab2, step 4
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
        if (argc != 2) {  // check correct usage
		fprintf(stderr, "usage: %s <n connections> \n", argv[0]);
		exit(1);
	}
        //Declare and values to n (n connections), np (np parralel connections), RTT0, RTT1, RTT2, RTTHTTP, RTTDNS, .. 
        int obj,RTT0, RTT1, RTT2, RTTHTTP, RTTDNS, mulOBJ, n, np, persis, nonpersis;
	n = atoi(argv[1]);
	RTT0 = 3;
	RTT1 = 20;
	RTT2 = 26;
	RTTHTTP = 47;
	RTTDNS = RTT0 + RTT1 + RTT2;
	obj = RTTDNS + 2*RTTHTTP;
	mulOBJ = RTTDNS + 2*7*RTTHTTP;

        printf("One object: %d msec\n", obj);
        printf("Non-Persistent 6 objects: %d msec\n",mulOBJ);

        //find how many np (parralel connections)
        np = n;

	persis = obj + RTTHTTP;
	nonpersis = RTTDNS + 2*RTTHTTP + 2*RTTHTTP;

        printf("%d parallel connection - Persistent: %d msec\n", np, persis);
        printf("%d parallel connection - Non-Persistent: %d msec\n", np, nonpersis);

return 0;
}
