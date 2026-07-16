#ifndef COAP_CLIENT_H
#define COAP_CLIENT_H

#include <iostream>
#include "coap3/coap.h"

class CoapClient
{
public:
    CoapClient(const std::string& ip, uint16_t port = 5683);
    ~CoapClient();

    bool connect(); //connexion

    bool put(const std::string& resource,
             const std::string& payload); //requete put

    bool get(const std::string& resource); //requete get

private:
    std::string serverIp;
    uint16_t serverPort;

    coap_context_t* context;
    coap_session_t* session;
};



#endif 