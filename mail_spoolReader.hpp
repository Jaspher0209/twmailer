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

class MailReader{
public:
    // Function to read mails from a spool file
    vector<string> list(const string &filepath) {
        vector<string> subjects = {};        
        
        //open spool file for reading
        ifstream inFile(filepath);
        if (!inFile.is_open()) {
            cerr << "Error opening file: " << filepath << endl;
            throw runtime_error("File open error");
        }

        //read mails and extract subjects into vector
        string line;
        while (getline(inFile, line)) {
            if(line.empty()) {
                break;
            }
            if(line.rfind("SUBJECT: ", 0) == 0) {           // Check if line starts with "Subject: "
                string subject = line.substr(9);            // Extract subject text
                subjects.push_back(subject);                // Add subject to vector
            }
        }
        
        inFile.close();                                     //close file
        return subjects;                                    //return vector of subjects
    }
};
#endif // MAIL_SPOOLREADER_HPP