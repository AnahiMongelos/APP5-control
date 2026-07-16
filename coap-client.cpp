#include "coap-client.h"
#include <cstring>
#include <iostream>

CoapClient::CoapClient(const std::string& ip, uint16_t port) {
  serverIp = ip;
  serverPort = port;

  context = nullptr;
  session = nullptr;
}

CoapClient::~CoapClient() {
  if (session != nullptr) {
    coap_session_release(session);
    session = nullptr;
  }
  if (context != nullptr) {
    coap_free_context(context);
    context = nullptr;
  }

  coap_cleanup();
}

bool CoapClient::connect(){
  coap_startup();

  context = coap_new_context(nullptr); //crée contexte mais choix automatique de l'adresse et du port

  if (context == nullptr) {
    std::cerr << "Failed to create CoAP context\n";

    return false;
  }

  //construire l'adresse du serveur
  coap_address_t coapAddress;
  coap_address_init(&coapAddress);

  coapAddress.addr.sin.sin_family = AF_INET;
  coapAddress.addr.sin.sin_port = htons(serverPort);


  inet_pton(AF_INET, serverIp.c_str(), &coapAddress.addr.sin.sin_addr);

  coapAddress.size = sizeof(coapAddress.addr.sin);


  // créer la session

  session = coap_new_client_session(context, nullptr, &coapAddress, COAP_PROTO_UDP);

  if (session == nullptr) {
    std::cerr << "Failed to create CoAP session\n";

    return false;
  }

  return true; 

}

bool CoapClient::put(const std::string& resource, const std::string& payload) {

}

bool CoapClient::get(const std::string& resource) {

}