//
// Created by Yopa on 23. 11. 2026..
//

#include "Server.h"

#include "../sockets/listener.h"

HTTPLIB::Server::Server(int domain, int type,
                        int protocol, int port, u_long interface, int bklg) {

    socket = new Listener(domain, type, protocol, port, interface, bklg);

}

HTTPLIB::Listener* HTTPLIB::Server::get_socket() {
    return socket;
}
