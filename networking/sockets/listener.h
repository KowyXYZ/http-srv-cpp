//
// Created by Yopa on 23. 11. 2026..
//

#ifndef UNTITLED3_LISTENER_H
#define UNTITLED3_LISTENER_H

#include <iostream>
#include "binding.h"



namespace HTTPLIB {
    class Listener : public Bind {
    private:
        int backlog;
        int is_listening;
    public:
        Listener(int domain, int type,
            int protocol, int port,
            u_long interface, int bklg);

        void start_listen();
    };
}

#endif //UNTITLED3_LISTENER_H
