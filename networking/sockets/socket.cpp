
#include "socket.h"

#include <cstdio>
#include <cstdlib>

HTTPLIB::Socket::Socket(int domain, int type,
                        int protocol, int port, u_long interface) {

    // define address struct
    address.sin_family = domain;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(interface);

    //establish connection
    sock = socket(domain, type, protocol);

    //test if connected
    test_connection(sock);

}

//test connection

void HTTPLIB::Socket::test_connection(int item) {
    if (item < 0) {
        perror("Failed to connect");
        exit(EXIT_FAILURE);
    }
}

//getters

struct sockaddr_in HTTPLIB::Socket::get_address() {
    return address;
}

int HTTPLIB::Socket::get_sock() {
    return sock;
}

int HTTPLIB::Socket::get_connection() {
    return connection;
}

//setter
void HTTPLIB::Socket::set_connection(int con) {
    connection = con;
}


