#ifndef LDAP_HPP
#define LDAP_HPP

#include <ldap.h>
#include <iostream>
#include <string>

bool ldapAuthenticate(const std::string& username, const std::string& password);
#endif