#ifndef MAIL_LIST_HPP
#define MAIL_LIST_HPP

#include <iostream>
#include <vector>
#include <cstring>      // memcpy
#include <sys/socket.h> // send, recv
using namespace std;

void sendVector(int sock, const std::vector<string> &vec)
{
    // 1. Größe senden
    size_t vectorSize = vec.size();
    send(sock, &vectorSize, sizeof(vectorSize), 0);

    // 2. Daten senden
    for (auto &str : vec)
    {
        size_t len = str.size();
        send(sock, &len, sizeof(len), 0);
        send(sock, str.c_str(), len, 0);
    }
}

std::vector<std::string> recvVector(int sock)
{
    size_t count;
    recv(sock, &count, sizeof(count), 0);

    std::vector<std::string> vec;

    /*
    if(count == 0){
        return vec;
    }
    vec.reserve(count);
    */


    try{
        for (size_t i = 0; i < count; ++i)
        {
            size_t len;
            recv(sock, &len, sizeof(len), 0);
    
            std::string str(len, '\0');
            recv(sock, str.data(), len, 0);
    
            vec.push_back(str);
        }
    
        return vec;
    } catch(exception e){
        cerr << "Error receiving vector from socket." << endl;
        return {};
    }
}

#endif // MAIL_LIST_HPP