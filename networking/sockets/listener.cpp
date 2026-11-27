//
// Created by Yopa on 23. 11. 2026..
//

#include "listener.h"
#include "binding.h"
#include "socket.h"

HTTPLIB::Listener::Listener(int domain, int type,
    int protocol, int port, u_long interface,
    int bklg) : Bind(domain, type, protocol, port, interface) {
    backlog = bklg;
    start_listen();
    test_connection(is_listening);

}

void HTTPLIB::Listener::start_listen() {
    is_listening = listen(get_sock(), backlog);
}
