#include "ldap_auth.hpp"
#include <ldap.h>
#include <iostream>

bool ldapAuthenticate(const std::string& username, const std::string& password)
{   
    LDAP *ld = nullptr;
    int rc;

    const char *ldapUri = "ldap://ldap.technikum-wien.at:389";
    int ldapVersion = LDAP_VERSION3;

    //init connection to ldap
    rc = ldap_initialize(&ld, ldapUri);
    if (rc != LDAP_SUCCESS) {
        std::cerr << "LDAP init failed: " << ldap_err2string(rc) << std::endl;
        return false;
    }

    //set the version
    rc = ldap_set_option(ld, LDAP_OPT_PROTOCOL_VERSION, &ldapVersion);
    if (rc != LDAP_OPT_SUCCESS) {
        std::cerr << "LDAP version set failed: " << ldap_err2string(rc) << std::endl;
        ldap_unbind_ext_s(ld, nullptr, nullptr);
        return false;
    }

    //activate the tls
    rc = ldap_start_tls_s(ld, nullptr, nullptr);
    if (rc != LDAP_SUCCESS) {
        std::cerr << "LDAP TLS start failed: " << ldap_err2string(rc) << std::endl;
        ldap_unbind_ext_s(ld, nullptr, nullptr);
        return false;
    }

    // build user DN
    std::string userDN = "uid=" + username + ",ou=people,dc=technikum-wien,dc=at";

    BerValue cred;
    cred.bv_val = (char *)password.c_str();
    cred.bv_len = password.length();
    BerValue *servercredp;

    //binding 
    rc = ldap_sasl_bind_s(
        ld,
        userDN.c_str(),
        LDAP_SASL_SIMPLE,
        &cred,
        nullptr,
        nullptr,
        &servercredp
    );

    if (rc != LDAP_SUCCESS) {
        ldap_unbind_ext_s(ld, nullptr, nullptr);
        return false;
    }

    ldap_unbind_ext_s(ld, nullptr, nullptr);
    return true;

}
