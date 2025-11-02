#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <filesystem>
#include "serverSocket.hpp"
#include "mail_send.hpp"
#include "mail_spoolAppender.hpp"
#include "mail_spoolReader.hpp"
#include "mail_list.hpp"
#include "mail_delete.hpp"

using namespace std;
namespace fs = std::filesystem;

int main(int argc, char *argv[])
{
    if (argc < 1)
    {
        cerr << "Usage: " << argv[0] << endl;
        return -1;
    }

    // server port number (std::stoi(string) to convert string to int)
    int port = std::stoi(argv[1]);
    fs::path spoolDirectoryName = argv[2];

    // Check if directory exists, if not create one
    if (!fs::exists(spoolDirectoryName)) {
        std::cout << "Directory does not exist, creating...\n";
        if (!fs::create_directories(spoolDirectoryName)) {
            std::cerr << "Error: Could not create directory!\n";
            return 1;
        }
    }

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

    // accept client connections in a loop
    while (true)
    {
        int clientSocket = serverSocket.acceptConnection();

        if (clientSocket == -1)
        {
            continue; // try accepting the next connection
        }

        //start here with fork()
        pid_t pid = fork();

        if (pid < 0)
        {
            cerr << "Fork failed" << endl;
            close(clientSocket);
            continue;
        }

        if (pid == 0)
        {                                                                   // child process
            serverSocket.~ServerSocket();                                   // close the listening socket in child
            cout << "New client connected. Child process " << getpid() << " handling client." << endl;

            // receive data
            while (true)
            {
                string message;
                char commandBuffer[1024] = {0};

                // Receive command from client
                recv(clientSocket, commandBuffer, sizeof(commandBuffer), 0);
                cout << "Client (" << getpid() << "): " << commandBuffer << endl;

                // Receive mail data and save to spool file
                if (string(commandBuffer) == "SEND")
                {
                    MailAppender fileHandler;        // file handler object to save mails
                    char mailDataBuffer[1024] = {0}; // buffer to hold received mail data

                    recv(clientSocket, mailDataBuffer, sizeof(mailDataBuffer), 0); // receive mail data
                    string mailBuffer = string(mailDataBuffer);                    // convert char buffer to string for processing

                    // validate mail data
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

                    fileHandler.saveMailToFile(mailBuffer, spoolDirectoryName);            // save mail data to spool file
                    memset(mailDataBuffer, 0, sizeof(mailDataBuffer)); // clear buffer for next mail
                }

                // List mails for a recipient
                if (string(commandBuffer) == "LIST")
                {
                    // prompt client for recipient username
                    message = "Enter a username: ";
                    send(clientSocket, message.c_str(), message.length(), 0);

                    // receive recipient username from client
                    char tmpBuffer[1024] = {0};
                    recv(clientSocket, tmpBuffer, sizeof(tmpBuffer), 0);

                    // start reading mails from spool file
                    MailReader mailReader;
                    string filePath = "./" + string(spoolDirectoryName) +  "/" + string(tmpBuffer) + "_spool.txt"; // construct file path based on recipient

                    // prepare vector and send mail subjects to client   || manage error handling by input validation
                    try
                    {
                        vector<string> mails = mailReader.list(filePath);
                        sendVector(clientSocket, mails);
                    }
                    catch (exception e)
                    {
                        message = "ERR: This user has no messages!\n";
                        send(clientSocket, message.c_str(), message.length(), 0);
                        cerr << "Error: User " << string(tmpBuffer) << " not found!" << endl;
                    }

                    memset(tmpBuffer, 0, sizeof(tmpBuffer)); // Clear buffer for next message
                }

                //READ Messages
                if (string(commandBuffer) == "READ")
                {
                    char username_Buf[1024] = {0};
                    char subjectBuffer[1024] = {0};
                    MailReader mailReader;
                    vector<string> mails;
                    int subjectIndex;

                    // ask and receive username from client
                    message = "Enter a recipient username: ";
                    send(clientSocket, message.c_str(), message.length(), 0);
                    recv(clientSocket, username_Buf, sizeof(username_Buf), 0);
                    string filePath = "./" + string(spoolDirectoryName) +  "/" + string(username_Buf) + "_spool.txt";;

                    // prüfe ob username existiert
                    try
                    {
                        mails = mailReader.readMailContent(filePath);
                    }
                    catch (exception e)
                    {
                        cerr << "Error reading mail content for user: " << string(username_Buf) << endl;
                        message = "ERR";
                        send(clientSocket, message.c_str(), message.length(), 0);
                        memset(username_Buf, 0, sizeof(username_Buf));
                        memset(subjectBuffer, 0, sizeof(subjectBuffer));
                        continue;
                    }

                    // ask and receive subject number from client
                    message = "Enter subject number: ";
                    send(clientSocket, message.c_str(), message.length(), 0);
                    recv(clientSocket, subjectBuffer, sizeof(subjectBuffer), 0);
                    subjectIndex = stoi(string(subjectBuffer)) - 1; // convert to int

                    // prüfe ob nachrichten exitieren
                    try
                    {
                        string mailContent = mails.at(subjectIndex);
                        send(clientSocket, mailContent.c_str(), mailContent.length(), 0);
                    }
                    catch (exception e)
                    {
                        cerr << "Error reading mail content for at: " << subjectIndex << endl;
                        message = "ERR";
                        send(clientSocket, message.c_str(), message.length(), 0);
                        memset(username_Buf, 0, sizeof(username_Buf));
                        memset(subjectBuffer, 0, sizeof(subjectBuffer));
                        continue;
                    }

                    memset(username_Buf, 0, sizeof(username_Buf));
                    memset(subjectBuffer, 0, sizeof(subjectBuffer));
                }

                
                //delete Messages
                if (string(commandBuffer) == "DELETE")
                {
                    char username_Buf[1024] = {0};
                    char subjectBuffer[1024] = {0};
                    MailReader mailReader;
                    vector<string> mails;
                    int subjectIndex;

                    // ask and receive username from clientS
                    message = "Enter a recipient username: ";
                    send(clientSocket, message.c_str(), message.length(), 0);
                    recv(clientSocket, username_Buf, sizeof(username_Buf), 0);
                    string filePath = "./" + string(spoolDirectoryName) +  "/" + string(username_Buf) + "_spool.txt";
                   
                    // ask and receive subject number from client
                    message = "Enter subject number: ";
                    send(clientSocket, message.c_str(), message.length(), 0);
                    recv(clientSocket, subjectBuffer, sizeof(subjectBuffer), 0);
                    
                    //incase if user sends something else then numbers
                    subjectIndex = stoi(string(subjectBuffer)) - 1; // convert to int                  
                    mails = mailReader.getMessages(filePath);
                    
                    //response
                    if(!updateMessagesInSpool(mails, filePath, subjectIndex)){
                        message = "ERR";
                        send(clientSocket, message.c_str(), message.length(), 0);
                    }else {
                        message = "OK";
                        send(clientSocket, message.c_str(), message.length(), 0);
                    }

                    memset(username_Buf, 0, sizeof(username_Buf));
                    memset(subjectBuffer, 0, sizeof(subjectBuffer));
                }

                // quitting client
                if (string(commandBuffer) == "QUIT")
                {
                    cout << "Client (" << getpid() << "): left the server." << endl;
                    break;
                }

                memset(commandBuffer, 0, sizeof(commandBuffer)); // Clear buffer for next message
            }

            close(clientSocket);
            exit(0); // end child process
        }
        else
        {                               // parent process
            close(clientSocket);        // close the client socket in parent
        }
    }

    serverSocket.~ServerSocket();
    return 0;
}