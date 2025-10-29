#include <iostream>
#include "serverSocket.hpp"
#include "mail_send.hpp"
#include "mail_spoolAppender.hpp"
#include "mail_spoolReader.hpp"
#include "mail_list.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 1)
    {
        cerr << "Usage: " << argv[0] << endl;
        return -1;
    }

    // server port number (std::stoi(string) to convert string to int)
    int port = std::stoi(argv[1]);

    // create server socket
    ServerSocket serverSocket(port);

    // bind and listen
    if (!serverSocket.bindSocket())
    {
        return -1;
    }
    if (!serverSocket.listenSocket())
    {
        return -1;
    }

    cout << "\nServer listening on port: " << port << "\nWaiting for connections..." << endl;

    // accept a client connection
    int clientSocket = serverSocket.acceptConnection();

    if (clientSocket == -1)
    {
        return -1;
    }

    //----Block to receive data from client----
    cout << "Client connected." << endl;

    // receive data
    while (true)
    {
        string message;
        char commandBuffer[1024] = {0};

        // Receive command from client
        recv(clientSocket, commandBuffer, sizeof(commandBuffer), 0);
        cout << "Client: " << commandBuffer << endl;

        // Receive mail data and save to spool file
        if (string(commandBuffer) == "SEND")
        {
            MailAppender fileHandler;                                                    // file handler object to save mails
            char mailDataBuffer[1024] = {0};                                            // buffer to hold received mail data

            recv(clientSocket, mailDataBuffer, sizeof(mailDataBuffer), 0);              // receive mail data
            string mailBuffer = string(mailDataBuffer);                                 // convert char buffer to string for processing

            //validate mail data
            if (!validateMailData(mailBuffer))
            {
                message = "ERROR: Invalid mail data format.";
                send(clientSocket, message.c_str(), message.length(), 0);
                continue;
            }
            else
            {
                message = "Mail data received successfully.";
                send(clientSocket, message.c_str(), message.length(), 0);
            }

            fileHandler.saveMailToFile(mailBuffer);                // save mail data to spool file
            memset(mailDataBuffer, 0, sizeof(mailDataBuffer));                          // clear buffer for next mail
        }

        // List mails for a recipient
        if(string(commandBuffer) == "LIST")
        {
            //prompt client for recipient username
            message = "Enter a recipient to fetch mails for: ";
            send(clientSocket, message.c_str(), message.length(), 0);

            //receive recipient username from client
            char tmpBuffer[1024] = {0};
            recv(clientSocket, tmpBuffer, sizeof(tmpBuffer), 0);

            //start reading mails from spool file
            MailReader mailReader;
            string filePath = "./mails/" + string(tmpBuffer) + "_spool.txt";        //construct file path based on recipient
            
            //prepare vector and send mail subjects to client
            vector<string> mails = mailReader.list(filePath);
            sendVector(clientSocket, mails);

            memset(tmpBuffer, 0, sizeof(tmpBuffer));                                // Clear buffer for next message
        }

        //incomplete
        if(string(commandBuffer) == "READ")
        {
            //prompt client for recipient username
            message = "Enter a recipient to read mails for: ";
            send(clientSocket, message.c_str(), message.length(), 0);

            //receive recipient username from client
            char tmpBuffer[1024] = {0};
            recv(clientSocket, tmpBuffer, sizeof(tmpBuffer), 0);

            //start reading mails from spool file
            MailReader mailReader;
            string filePath = "./mails/" + string(tmpBuffer) + "_spool.txt";        //construct file path based on recipient
            
            //prepare vector and send mail subjects to client
            vector<string> mails = mailReader.list(filePath);
            sendVector(clientSocket, mails);

            memset(tmpBuffer, 0, sizeof(tmpBuffer));                                // Clear buffer for next message
        }

        if(string(commandBuffer) == "DELETE"){
            cout << "In development.." << endl;
        }

        if (string(commandBuffer) == "QUIT")
        {
            cout << "Exiting server." << endl;
            break;
        }

        memset(commandBuffer, 0, sizeof(commandBuffer));                                // Clear buffer for next message
    }

    serverSocket.~ServerSocket();
    return 0;
}