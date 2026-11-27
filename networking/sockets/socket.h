//
// Created by Yopa on 21. 11. 2026..
//

#ifndef UNTITLED3_SOCKET_H
#define UNTITLED3_SOCKET_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>

namespace HTTPLIB {
    class Socket {
    private:
        struct sockaddr_in address;
        int sock;
        int connection;


    public:

        //definers
        Socket(int domain, int type,
            int protocol, int port,
            u_long interface);

        //virtual to connect to network connect or bind
        virtual int network_connect(int sock,
            struct sockaddr_in address) = 0;


        //test connection
        void test_connection(int);

        //getter funcs

        struct sockaddr_in get_address();
        int get_sock();
        int get_connection();

        //setter
        void set_connection(int);
    };

}

#endif //UNTITLED3_SOCKET_H
