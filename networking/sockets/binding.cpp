//
// Created by Yopa on 21. 11. 2026..
//

#include "binding.h"


// constructor
HTTPLIB::Bind::Bind(int domain, int type,
    int protocol, int port, u_long interface) : Socket(domain,
        type, protocol, port, interface) {
    set_connection(network_connect(get_sock(), get_address()));
    test_connection(get_connection());
}


// Definition of biding ( connect )
int HTTPLIB::Bind::network_connect(int sock, struct sockaddr_in address) {
    return bind(sock, (struct sockaddr *)&address, sizeof(address));
}

