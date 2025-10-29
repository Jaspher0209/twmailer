#include "clientSocket.hpp"

using namespace std;

ClientSocket::ClientSocket(uint16_t port) : port(port) {
    clientSocketFD = socket(AF_INET, SOCK_STREAM, 0); // IPv4, TCP
    if (clientSocketFD == -1) {
        cerr << "Socket creation failed: " << strerror(errno) << endl;
    }

    //Server address setup not client address
    serverAddr.sin_family = AF_INET;                       // IPv4   
    serverAddr.sin_port = htons(port);                     // Convert port number to network byte order
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);        // Accept connections from any IP address
}

ClientSocket::~ClientSocket() {
    close(clientSocketFD);
}


bool ClientSocket::connectToServer(const std::string& ipAddress) {

    //serverAddr.sin_addr.s_addr = inet_addr(ipAddress.c_str());              // Set server IP address (old code for research)
    
    // Set server IP address
    struct in_addr addr;
    if (serverAddr.sin_addr.s_addr = inet_aton(ipAddress.c_str(), &addr) == 0) {
        cerr << "Invalid IP address format: " << ipAddress << endl;
        return false;
    }

    //Connect to server
    int connection = connect(clientSocketFD, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (connection == -1) {
        cerr << "Connection to server failed: " << strerror(errno) << endl;
        return false;
    }
    return true;
}


int ClientSocket::getSocketFD() const {
    return clientSocketFD;
}

