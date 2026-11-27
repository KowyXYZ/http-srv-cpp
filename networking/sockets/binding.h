//
// Created by Yopa on 21. 11. 2026..
//

#ifndef UNTITLED3_BINDING_H
#define UNTITLED3_BINDING_H
#include "socket.h"

namespace HTTPLIB {
    class Bind : public Socket {
    private:
        int binding;
        int network_connect(int sock, struct sockaddr_in address);

    public:
        //constructor
        Bind(int domain, int type,
            int protocol, int port,
            u_long interface);

        int get_bind();
        

    };
}

#endif //UNTITLED3_BINDING_H
