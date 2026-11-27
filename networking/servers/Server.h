//
// Created by Yopa on 23. 11. 2026..
//

#ifndef UNTITLED3_SERVER_H
#define UNTITLED3_SERVER_H

#include "../httplib-networking.h"
#include <unistd.h>

namespace HTTPLIB {
    class Server {
    private:
        Listener* socket;
        virtual void accepter() = 0;
        virtual void handler() = 0;
        virtual void responder() = 0;
        


    public:
        Server(int domain, int type, int protocol,
            int port, u_long interface, int bklg);

        virtual void launch() = 0;

        Listener* get_socket();

        struct Reply {
            std::string status;
            std::string type;
            std::string body;
        };

        Reply decide(const char* buffer);

    };
}



#endif //UNTITLED3_SERVER_H
