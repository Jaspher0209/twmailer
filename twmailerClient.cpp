#include <iostream>
#include "clientSocket.hpp"
#include "mail_send.hpp"
#include "mail_list.hpp"
#include "mypw.h"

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

    // persistent login state
    bool loggedIn = false;
    string currentUser = "";

    // connect and interact with server
    while (true)
    {
        char serverBuffer[1024] = {0};
        string message;

        // read command from user (send to server inside each handler)
        cout << "[Client]: ";
        getline(cin, message);

        // require login for most commands
        if (message != "LOGIN" && message != "QUIT" && !loggedIn) {
            cout << "Please login first (use LOGIN)" << endl;
            continue;
        }

        // LOGIN (WORKS AND RECEIVES RESPONSES)
        if (message == "LOGIN")
        {
            string username, password;

            // send LOGIN command
            send(clientSocketFD, message.c_str(), message.length(), 0);

            // ask user
            cout << "Enter username: ";
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);

            // read password without echo using mypw's getpass()
            password = getpass();
            send(clientSocketFD, password.c_str(), password.length(), 0);

            // receive result (check return value, trim CR/LF)
            int n = recv(clientSocketFD, serverBuffer, sizeof(serverBuffer) - 1, 0);
            if (n <= 0) {
                cerr << "Server closed connection or recv error" << endl;
                break;
            }
            serverBuffer[n] = '\0';
            string response(serverBuffer, n);

            // trim trailing CR/LF
            while (!response.empty() && (response.back() == '\n' || response.back() == '\r')) {
                response.pop_back();
            }

            cout << "Server: " << response << endl;

            // loggedIn -> set persistent state and currentUser for SEND
            if (response == "OK") {
                loggedIn = true;
                currentUser = username;
            }

            memset(serverBuffer, 0, sizeof(serverBuffer));
            continue;
        }

        // sending mail data
        if (message == "SEND")
        {
            // notify server we want to send (currentUser(loggedIn) ist now passed)
            send(clientSocketFD, message.c_str(), message.length(), 0);
            string mailData = sendMail(currentUser);

            send(clientSocketFD, mailData.c_str(), mailData.length(), 0); // send mail data
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);  // receive server response

            cout << "Server response: " << serverBuffer << endl;
            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        // List all messages
        if (message == "LIST")
        {
            string username;
            // notify server we want to list
            send(clientSocketFD, message.c_str(), message.length(), 0);

            // receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0); // receive server response
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            // enter username to list mails for
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);

            // manage error handling by input validation
            vector<string> mailSubjects = recvVector(clientSocketFD);
            int mailCount = mailSubjects.size();
            cout << "Mails for " << username << " (" << mailCount << " mails in spool):" << endl;

            int counter = 0;
            for (auto &subject : mailSubjects)
            {
                cout << "(" << counter + 1 << ") " << subject << "\n";
                counter++;
            }

            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        // READ Messages
        if (message == "READ")
        {
            string response;
            string username;
            string subjectIndex;
            // notify server we want to read
            send(clientSocketFD, message.c_str(), message.length(), 0);

            // receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            // enter username to read mails for
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);

            // receive prompt from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            response = string(serverBuffer);

            // error handling
            if (response == "ERR")
            {
                cout << "[Server response]: " << serverBuffer << endl;
                memset(serverBuffer, 0, sizeof(serverBuffer));
                continue;
            }

            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            // enter subject index to read
            getline(cin, subjectIndex);
            send(clientSocketFD, subjectIndex.c_str(), subjectIndex.length(), 0);

            // receive mail content from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            response = string(serverBuffer);

            // error handling
            if (response == "ERR")
            {
                cout << "[Server response]: " << serverBuffer << endl;
                memset(serverBuffer, 0, sizeof(serverBuffer));
                continue;
            }

            // print the chosen mail content
            cout << "\t==========Message Content==========\n"
                 << serverBuffer << endl;
            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        // delete Messages
        if (message == "DELETE")
        {
            string response;
            string username;
            string subjectIndex;
            // notify server we want to delete
            send(clientSocketFD, message.c_str(), message.length(), 0);

            // recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            // send username
            getline(cin, username);
            send(clientSocketFD, username.c_str(), username.length(), 0);

            // recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer;
            memset(serverBuffer, 0, sizeof(serverBuffer));

            // send username
            getline(cin, subjectIndex);
            send(clientSocketFD, subjectIndex.c_str(), subjectIndex.length(), 0);

            // recv message from server
            recv(clientSocketFD, serverBuffer, sizeof(serverBuffer), 0);
            cout << "[Server response]: " << serverBuffer << endl;

            memset(serverBuffer, 0, sizeof(serverBuffer));
        }

        // quitting client
        if (message == "QUIT")
        {
            // tell server we are quitting then exit
            send(clientSocketFD, message.c_str(), message.length(), 0);
            cout << "Logging off..." << endl;
            break;
        }
    }

    close(clientSocketFD);
    return 0;
}