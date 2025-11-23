#ifndef MAIL_SEND_HPP
#define MAIL_SEND_HPP

#include <iostream>
#include <string>
#include <sstream>
#include <cstring>
#include <fstream>

using namespace std;

// structure to hold mail data
struct Mail
{
    string sender;
    string recipient;
    string subject;
    string body;
};

// function to collect mail data from user and format it - CLIENT SIDE
string sendMail(string currentUser)         //changed here!!
{
    string mailData;  // formatted mail data to send
    struct Mail mail; // mail data structure
    mail.sender = currentUser;

    // collect mail data from user
    //cout << "Enter sender username: ";
    //getline(cin, mail.sender);
    cout << "Enter recipient username: ";
    getline(cin, mail.recipient);
    cout << "Enter subject: ";
    getline(cin, mail.subject);

    cout << "Enter your Message:\n";
    while (true)
    { // multi-line body input until last line with "."
        string line;
        getline(cin, line);
        if (line == ".")
        {
            break;
        }
        mail.body += line + "\n";
    }

    // format mail data
    // todo: format this better
    mailData = "FROM: " + mail.sender + "\n" +
               "TO: " + mail.recipient + "\n" +
               "SUBJECT: " + mail.subject + "\n" +
               "-MESSAGE-\n" + mail.body;

    return mailData;
}

// function to validate mail data format - SERVER SIDE
bool validateMailData(const string &mailData)
{
    istringstream stream(mailData); // use string stream to parse mail data
    string line;                    // to hold each line

    // validate each field based on simple criteria (FROM, TO length > 8, SUBJECT length <= 80)
    while (getline(stream, line))
    {
        if (line.find("FROM: ") == 0)
            if (line.substr(6).length() > 8)
                return false;
        if (line.find("TO: ") == 0)
            if (line.substr(4).length() > 8)
                return false;
        if (line.find("SUBJECT: ") == 0)
            if (line.substr(9).length() > 80)
                return false;
    }

    return true;
}

#endif // MAIL_SEND_HPP