/*
    htons - host to network short
    htonl - host to network long
    --------------------------------------
    ntohs - network to host short
    ntohl - network to host long

    --> These functions are used to convert values between host byte order and network byte order.
*/

#include "serverSocket.hpp"

using namespace std;

ServerSocket::ServerSocket(uint16_t port) : port(port) {
    serverSocketFD = socket(AF_INET, SOCK_STREAM, 0);           // IPv4, TCP  ||  syntax: socket(domain, type, protocol)
    if (serverSocketFD == -1) {
        cerr << "Socket creation failed: " << strerror(errno) << endl;
    }

    serverAddr.sin_family = AF_INET;                            // IPv4   
    serverAddr.sin_port = htons(port);                          // Convert port number to network byte order
    //serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);           // Accept connections from any IP address (0.0.0.0)
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");        // Accept connections from IP address in Loopback (localhost)
}

ServerSocket::~ServerSocket() {
    close(serverSocketFD);
}

bool ServerSocket::bindSocket() {
    int binder = bind(serverSocketFD, (struct sockaddr*)&serverAddr, sizeof(serverAddr));           //syntax: bind(socket, address, address_len)
    if (binder == -1) {
        cerr << "Bind failed: " << strerror(errno) << endl;
        return false;
    }
    return true;
}

bool ServerSocket::listenSocket(int backlog) {
    int listener = listen(serverSocketFD, backlog);                                      //syntax: listen(socket, backlog)
    if (listener == -1) {
        cerr << "Listen failed: " << strerror(errno) << endl;
        return false;
    }
    return true;
}

int ServerSocket::acceptConnection() {
    int clientSocket = accept(serverSocketFD, nullptr, nullptr);                          //syntax: accept(socket, address, address_len)
    if (clientSocket == -1) {
        cerr << "Accept failed: " << strerror(errno) << endl;
        return -1;
    }
    return clientSocket;
}

int ServerSocket::getSocketFD() const {
    return serverSocketFD;
}

