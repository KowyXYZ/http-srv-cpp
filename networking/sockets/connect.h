//
// Created by Yopa on 21. 11. 2026..
//

#ifndef UNTITLED3_CONNECT_H
#define UNTITLED3_CONNECT_H

#include "socket.h"

namespace HTTPLIB {
    class Connect : public Socket {
    public:
        Connect(int domain, int type, int protocol, int port, u_long interface);
        int network_connect(int sock, struct sockaddr_in address);
    };
}

#endif //UNTITLED3_CONNECT_H