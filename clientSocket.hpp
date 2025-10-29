#ifndef CLIENT_SOCKET_HPP
#define CLIENT_SOCKET_HPP

#include <iostream>
#include <sys/socket.h>         //socket(), bind(), listen(), accept(),..
#include <netinet/in.h>         //struct sockaddr_in
#include <arpa/inet.h>          //inet_ntoa(), ...
#include <unistd.h>             //read(), write(), close()
#include <errno.h>              //global var errno
#include <string>
#include <cstring>              //strerror()


class ClientSocket {
public:
    ClientSocket(uint16_t port);                // Constructor
    ~ClientSocket();                            // Destructor
    bool connectToServer(const std::string& ipAddress); // Connect to server
    int getSocketFD() const;                    // Get the socket file descriptor
private:
    int clientSocketFD;
    uint16_t port;
    sockaddr_in serverAddr;
};  

#endif // CLIENT_SOCKET_HPP