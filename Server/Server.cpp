#include <iostream>
#include <sys/socket.h>
int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0); // af_int means ipv4,  // sock stream is passed in for tcp/ip protocol 
    
    if (server_fd == 0)
    {

    }
    
    return 0; // this returns -1 if the socket function fails for some reason
}