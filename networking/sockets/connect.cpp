//
// Created by Yopa on 21. 11. 2026..
//

#include "connect.h"
#include "socket.h"

HTTPLIB::Connect::Connect(int domain, int type, int protocol,
    int port, u_long interface) : Socket(domain,
        type, protocol, port, interface){
    set_connection(network_connect(get_sock(), get_address()));
    test_connection(get_connection());
}

int HTTPLIB::Connect::network_connect(int sock, struct sockaddr_in address) {
    return connect(sock, (struct sockaddr *)&address, sizeof(address));
}