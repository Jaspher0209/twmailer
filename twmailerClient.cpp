#include <iostream>
#include "clientSocket.hpp"
#include "mail_send.hpp"
#include "mail_list.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 1)
    {
        cerr << "Usage: " << argv[0] << endl;
        return -1;
    }

    string ipAddress = argv[1];    // server IP address
    int port = std::stoi(argv[2]); // server port number

    // create client socket
    ClientSocket clientSocket(port);

    /// connect to server
    if (!clientSocket.connectToServer(ipAddress))
    {
        return -1;
    }
    cout << "Connected to server at " << ipAddress << ":" << port << endl;

    int clientSocketFD = clientSocket.getSocketFD();

    //=======================Block to send data to server=======================

    // connect and interact with server
    while (true)
    {
        char serverBuffer[1024] = {0};
        string message;

        // sending command to server
        cout << "[Client]: ";
        getline(cin, message);
        send(clientSocketFD, message.c_str(), message.length(), 0);

        // sending mail data
        if (message == "SEND")
        {
            string mailData = sendMail();

            send(clientSocketFD, mailData.c_str(), mailData.length(), 0);              //send mail data
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);               //receive server response
            
            cout << "Server response: " << serverBuffer << endl;
            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        //List all messages
        if(message == "LIST")
        {        
            string username;
            //receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);               //receive server response            
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            //enter username to list mails for
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);

            //manage error handling by input validation
            vector<string> mailSubjects = recvVector(clientSocketFD);
            int mailCount = mailSubjects.size();
            cout << "Mails for <" << username << "> (You have " << mailCount << " mails):" << endl;
                
            int counter = 0;
            for(auto& subject : mailSubjects){
                cout << "(" << counter+1 << ") " << subject << "\n";
                counter++;
            }

            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        //READ Messages
        if(message == "READ")
        {
            string response;
            string username;
            string subjectIndex;

            //receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);                           
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            //enter username to read mails for
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);           
            
            //receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            response = string(serverBuffer);

            //error handling
            if(response == "ERR"){
                cout << "[Server response]: " << serverBuffer << endl;
                memset(serverBuffer, 0, sizeof(serverBuffer));
                continue;
            }
            
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            //enter subject index to read
            getline(cin, subjectIndex);
            send(clientSocketFD, subjectIndex.c_str(), subjectIndex.length(), 0);
            
            //receive mail content from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            response = string(serverBuffer);

            //error handling
            if(response == "ERR"){
                cout << "[Server response]: " << serverBuffer << endl;
                memset(serverBuffer, 0, sizeof(serverBuffer));
                continue;
            }

            //print the chosen mail content
            cout << "\t==========Message Content==========\n" << serverBuffer << endl;
            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        //delete Messages
        if(message == "DELETE"){
            string response;
            string username;
            string subjectIndex;

            //recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);                           
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));
            
            //send username
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);
            
            //recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            //send username
            getline(cin, subjectIndex);
            send(clientSocketFD, subjectIndex.c_str(), subjectIndex.length(), 0);

            //recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer << endl;
            
            memset(serverBuffer, 0, sizeof(serverBuffer));
        }
        
        // quitting client
        if (message == "QUIT")
        {
            cout << "Logging off..." << endl;
            break;
        }
    }

    close(clientSocketFD);
    return 0;
}