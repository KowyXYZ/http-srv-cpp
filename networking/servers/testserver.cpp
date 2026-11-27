//
// Created by Yopa on 23. 11. 2026..
//

#include "testserver.h"

#include <cstring>
#include <string>

std::string client_name;
std::string client_year;




HTTPLIB::testserver::testserver() : Server(AF_INET, SOCK_STREAM, 0, 8080, INADDR_ANY, 10) {
    launch();
}

void HTTPLIB::testserver::accepter() {
    struct sockaddr_in address = get_socket()->get_address();
    int addrlen = sizeof(address);
    new_socket = accept(get_socket()->get_sock(),
        (struct sockaddr*)&address, (socklen_t*)&addrlen);

    read(new_socket, buffer, 30000);
}

std::string take_body(const char* buffer) {
    std::string raw(buffer);
    auto header_end = raw.find("\r\n\r\n");
    if (header_end == std::string::npos) return "";
    std::string headers = raw.substr(0, header_end);
    std::string body = raw.substr(header_end + 4);
    auto len_pos = headers.find("Content-Length:");
    if (len_pos == std::string::npos) return body;
    std::string len_text = headers.substr(len_pos + 15);
    int content_length = std::stoi(len_text);
    if (body.size() > static_cast<size_t>(content_length))
        body.resize(content_length);
    return body;
}

std::string value_of(const std::string& body, std::string key) {
    auto pos = body.find("\"" + key + "\"");
    if (pos == std::string::npos) return "";
    pos = body.find(':', pos);
    if (pos == std::string::npos) return "";
    pos += 1;
    while (pos < body.size() && body[pos] == ' ') pos += 1;
    if (pos < body.size() && body[pos] == '"') {
        pos += 1;
        auto end = body.find('"', pos);
        if (end == std::string::npos) return "";
        return body.substr(pos, end - pos);
    }
    auto end = pos;
    while (end < body.size() && body[end] != ',' && body[end] != '}')
        end += 1;
    return body.substr(pos, end - pos);
}

std::string http_response(const std::string& status, const std::string& type, const std::string& body) {
    return status + "\r\n" 
    + "Content-Type: " + type + "\r\n" 
    + "Content-Length: " + std::to_string(body.size())
    + "\r\n" + "Connection: close\r\n" + "\r\n" + body;
}

void HTTPLIB::testserver::handler() {

    Reply reply = decide(buffer);
    pending_status = reply.status;
    pending_type = reply.type;
    pending_body = reply.body;
    
    std::cout << buffer << std::endl;
}

void HTTPLIB::testserver::responder() {
    
    std::string response = http_response(pending_status, pending_type, pending_body);
    write(new_socket, response.data(), response.size());
    close(new_socket);

}

void HTTPLIB::testserver::launch() {
    while (true) {
        std::cout << "=== WAITING ===" << std::endl;
        accepter();
        handler();
        responder();
        std::cout << "=== DONE ===" << std::endl;
    }
}

HTTPLIB::Server::Reply HTTPLIB::Server::decide(const char* buffer){
    std::string raw ( buffer );
    auto line_end = raw.find("\r\n");
    std::string line = raw.substr(0, line_end);
    auto sp1 = line.find(' ');
    auto sp2 = line.find(' ', sp1 + 1);
    std::string method = line.substr(0, sp1);
    std::string path = line.substr(sp1 + 1, sp2 - (sp1 - 1));
    Reply out; 
    out.status = "HTTP/1.1 200 OK";
    out.type = "text/plain; charset=utf-8"; 

    if (method == "GET"){
        out.body = "GET Route from server";
    } else if (method == "POST" && path == "/users"){
        std::string body = take_body(buffer);
        std::string name = value_of(body, "name");
        std::string year = value_of(body, "year");
        out.type = "application/json";
        out.body = "{\"ok\": true, \"name\":\"" + name + "\", \"year\":\"" + year + "\"}";
} else {
    out.status = "HTTP/1.1 404 Not Found";
    out.type = "text/plain; charset=utf-8";
    out.body = "404 Not Found";
}
return out;
}
