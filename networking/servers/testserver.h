//
// Created by Yopa on 23. 11. 2026..
//

#ifndef UNTITLED3_TESTSERVER_H
#define UNTITLED3_TESTSERVER_H

#include "Server.h"

namespace HTTPLIB {
    class testserver : public Server{
    private:
        char buffer[30000] = {0};
        
        int new_socket;
        void accepter();
        void handler();
        void responder();
        
    public:
        std::string pending_status;
        std::string pending_type;
        std::string pending_body;
        testserver();
        void launch();

        



    };
}


#endif //UNTITLED3_TESTSERVER_H
