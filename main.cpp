#include <iostream>
#include "coap-client.h"

int main()
{
    std::cout << "Libcoap fonctionne !" << std::endl;

    coap_startup();

    std::cout << "CoAP initialise !" << std::endl;

    coap_cleanup();

    return 0;
}