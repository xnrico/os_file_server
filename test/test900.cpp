#include <cassert>
#include <cstdlib>
#include <cstring>  //strlen
#include <iostream>

#include "fs_client.h"

int main(int argc, char *argv[]) {
    char *server;
    int server_port;
    int status;
    

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    for (size_t i = 0; i < 20; i++) {
        status = fs_create("iaro", (std::string("/dir") + std::to_string(i)).c_str(),'d');
        assert(!status);
    }

    for (size_t i = 0; i < 66; i++) {
        status = fs_create("iaro", (std::string("/dir0/dir") + std::to_string(i)).c_str(), 'd');
        assert(!status);
    }
    for (size_t i = 0; i < 55; i++) {
        status = fs_create("iaro", (std::string("/dir1/dir") + std::to_string(i)).c_str(), 'd');
        assert(!status);
    }
    for (size_t i = 0; i < 44; i++) {
        status = fs_create("iaro", (std::string("/dir2/dir") + std::to_string(i)).c_str(), 'd');
        assert(!status);
    }
    for (size_t i = 0; i < 33; i++) {
        status = fs_create("iaro", (std::string("/dir3/dir") + std::to_string(i)).c_str(), 'd');
        assert(!status);
    }

    return 0;
}