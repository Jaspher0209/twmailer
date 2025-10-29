#ifndef SERVER_SOCKET_HPP
#define SERVER_SOCKET_HPP

#include <iostream>
#include <sys/socket.h>         //socket(), bind(), listen(), accept(),..
#include <netinet/in.h>         //struct sockaddr_in
#include <arpa/inet.h>          //inet_ntoa(), ...
#include <unistd.h>             //read(), write(), close()
#include <errno.h>              //global var errno
#include <string>
#include <cstring>              //strerror()


class ServerSocket {
public:
    ServerSocket(uint16_t port);                // Constructor
    ~ServerSocket();                            // Destructor
    bool bindSocket();                          // Bind socket to address
    bool listenSocket(int backlog = 5);         // Listen for incoming connections
    int acceptConnection();                     // Accept a connection
    int getSocketFD() const;                    // Get the socket file descriptor
private:
    int serverSocketFD;
    uint16_t port;
    sockaddr_in serverAddr;
};  

#endif // SERVER_SOCKET_HPP