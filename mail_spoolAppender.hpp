#ifndef MAIL_SPOOLAPPENDER_HPP
#define MAIL_SPOOLAPPENDER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstring>
#include <fstream>

using namespace std;

class MailAppender
{
public:
    // function to save mail data to a file
    bool saveMailToFile(const string &mailData, string spoolDirectoryName)
    {
        istringstream stream(mailData);
        string filename;
        string recipient;
        string line;

        // extract recipient from mail data to determine filename
        while (getline(stream, line))
        {
            if (line.find("TO: ") == 0)
            {
                recipient = line.substr(4);
                break;
            }
        }

        filename = "./" + spoolDirectoryName + "/" + recipient + "_spool.txt"; // construct filename based on recipient

        ofstream outFile(filename, ios::app); // open file in append mode
        if (!outFile.is_open())
        {
            cerr << "Error opening file:" << filename << endl;
            return false;
        }

        outFile << mailData << "---\n"; // write mail data with separator
        outFile.close();
        return true;
    }

    // update spoolfiles for delete function
    void updateSpoolFile(string spoolDirectoryName, vector<string> mails)
    {

        ofstream outFile(spoolDirectoryName, std::ios::out | std::ios::trunc); // open file in append mode
        if (!outFile.is_open())
        {
            cerr << "Error opening file:" << spoolDirectoryName << endl;
        }

        for (auto &mail : mails)
        {
            outFile << mail;
        }

        outFile.close();
    }
};

#endif // MAIL_SPOOLAPPENDER_HPP
