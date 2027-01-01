#include <iostream>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

constexpr int PORT = 8080; // port number.
constexpr int BUFF_SIZE = 1024; // size of the buffers.
constexpr int MAX_CONNECTIONS = 10; // max size of the connection queue at a time.

/**
 * Find in the request header the type of request made to the server.
 */
std::string get_method (std::string req) {
    int last = req.find(" ");
    return req.substr(0, last);
}


/**
 * The server that handles multiple clients and provides a response.
 * Proof of concept before implementing my future openCV streaming server.
 */
int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0); // af_int means ipv4,  // sock stream is passed in for tcp/ip protocol 
    
    // making sure serversocket is correclty opened. 
    if (server_fd < 0)
    {
        std::cerr << "Server error code: " << server_fd;
        close(server_fd);
        return -1;
    }

    // configuring the socket, so we can bind to it again for each client connection.
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    
    int addrlen = sizeof(serverAddr);

    if (bind(server_fd, (struct sockaddr*)&serverAddr, addrlen) < 0)
    {
        std::cerr << "Bind error";
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, MAX_CONNECTIONS))
    {
        std::cerr << "Listening error.";
        close(server_fd);
        return -1;
    }

    std::cout << "Server Started on port" << PORT << std::endl;
    
    // we can accept up to MAXIMUM_CONNECTIONS number of clients;
    while (true)
    {
        // client socket file descriptor, taking in the addresss of our server, the socket, and the size of the the socket.
        int clientSocket = accept(server_fd, (sockaddr*) &serverAddr, (socklen_t*) &addrlen);

        // we can now communicate between the socket and the client.
        std::string request; 

        // receving data from the client. 
        char buffer[BUFF_SIZE] = {0};

        int read_data_length = read(clientSocket, buffer, BUFF_SIZE ); 
        
        std::cout << "Message from Client: " << buffer << std::endl;
        
        std::string request_method =  get_method(std::string(buffer));

        std::cout << "Method requested: " << request_method << std::endl;
        // sending response to the client, depending on the request given.
        std::string response = 
        "HTTP/1.1 200 OK\r\n" // http response header
        "Content-type:text/plane\r\n"
        "Connection:close\r\n\r\n" // close the connection after this.
        "Hello from the server :D ";

        send (clientSocket, response.c_str(), response.length(), 0);
        
        close(clientSocket);
    }



    close(server_fd);
    
    return 0; // this returns -1 if the socket function fails for some reason
}
