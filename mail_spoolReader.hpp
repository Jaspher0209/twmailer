#ifndef MAIL_SPOOLREADER_HPP
#define MAIL_SPOOLREADER_HPP

#include <iostream>
#include <stdlib.h>
#include <string>
#include <sstream>
#include <cstring>
#include <fstream>
#include <vector>

using namespace std;

class MailReader
{
public:
    // Function to return vector full of subjects
    vector<string> list(const string &filepath)
    {
        vector<string> subjects = {};

        // open spool file for reading
        ifstream inFile(filepath);
        if (!inFile.is_open())
        {
            cerr << "Error opening file: " << filepath << endl;
            throw runtime_error("File open error");
        }

        // read mails and extract subjects into vector
        string line;
        while (getline(inFile, line))
        {
            if (line.empty())
            {
                break;
            }
            if (line.rfind("SUBJECT: ", 0) == 0)
            {                                    // Check if line starts with "Subject: "
                string subject = line.substr(9); // Extract subject text
                subjects.push_back(subject);     // Add subject to vector
            }
        }

        inFile.close();  // close file
        return subjects; // return vector of subjects
    }

    // Function to return vector full of mail contents
    vector<string> readMailContent(const string &filepath)
    {
        vector<string> messages = {};

        ifstream inFile(filepath);
        if (!inFile.is_open())
        {
            cerr << "Error opening file: " << filepath << endl;
            throw runtime_error("File open error");
        }

        string line;
        string mailLine;
        string content; // save mail content

        while (getline(inFile, line))
        {
            if (line.empty())
            {
                break;
            }

            if (line.find("-MESSAGE-") == 0)
            {
                while (getline(inFile, mailLine))
                {
                    if (mailLine == "---") // end of mail
                    {
                        messages.push_back(content); // save mail content to vector
                        content = "";                // clear content for next mail
                        break;
                    }
                    content += mailLine + "\n"; // append line to content
                }
            }
        }

        inFile.close();
        return messages;
    }

    // Function to return vector full of mail data
    vector<string> getMessages(const string &filepath)
    {
        vector<string> mails = {};

        ifstream inFile(filepath);
        if (!inFile.is_open())
        {
            cerr << "Error opening file: " << filepath << endl;
            throw runtime_error("File open error");
        }

        string line;
        string content; // save mail content

        // receive all lines
        while (getline(inFile, line))
        {
            if (line.empty())
            {
                break;
            }

            content += line + "\n"; // append line to content
            if (line == "---")      // end of mail
            {
                mails.push_back(content); // save mail content to vector
                content = "";             // clear content for next mail
            }
        }

        // debug print mails
        /*
        for(const auto& mail : mails) {
            cout << mail << endl;
            cout << "------------------" << endl;
        }
        */
       
        inFile.close();
        return mails;
    }
};
#endif // MAIL_SPOOLREADER_HPP