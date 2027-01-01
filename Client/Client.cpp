#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <cstring>


/**
*
*
*/
int main(void)
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (clientSocket < 0)
    {
        std::cerr << "Server error code: " << clientSocket;
        close(clientSocket);
        return -1;
    }
    
    // defining the server address. 
    sockaddr_in serverAddress;
    
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    
    // making connection request with the server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, 
        sizeof(serverAddress)) < 0)
    {
        std::cerr << "Error while connecting";
        close(clientSocket);
        return -1;
    }

    // sending over data to the server!
    const char* message = "Hello server!";
    send (clientSocket, message, strlen(message), 0);

    close(clientSocket);

    return 0;
}