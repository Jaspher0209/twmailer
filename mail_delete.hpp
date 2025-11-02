#ifndef MAIL_DELETE_HPP
#define MAIL_DELETE_HPP

#include <iostream>
#include <vector>
#include <string>
#include <cstring>      // memcpy
#include <sys/socket.h> // send, recv
#include "mail_spoolAppender.hpp"

using namespace std;

// update spool file
bool updateMessagesInSpool(vector<string> mails, string filepath, int index)
{
    MailAppender spoolFileUpdater;

    cout << mails.size() << endl;

    try
    {
        if (index >= mails.size())
        {
            return false;
        }
        if (mails.empty())
        {
            return false;
        }
        mails.erase(mails.begin() + index);
        spoolFileUpdater.updateSpoolFile(filepath, mails);
        return true;
    }
    catch (exception e)
    {
        cerr << "Error!" << endl;
        return false;
    }
}
#endif // MAIL_DELETE_HPP