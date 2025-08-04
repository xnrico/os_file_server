#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// complicated test case with many valid writes

int main(int argc, char *argv[]) {
    char *server;
    int server_port;

    char buffer[FS_BLOCKSIZE];
    buffer[0] = '\0';

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    fs_create("user", "/project", 'd');
    fs_create("user", "/project/lib", 'd');
    fs_create("user", "/project/src", 'd');

    fs_create("user", "/projectile", 'd');
    fs_create("user", "/projecto", 'd');
    fs_create("user", "/projectee", 'd');

    fs_create("user", "/projectua", 'd');
    fs_create("user", "/iaaaa", 'd');
    fs_create("user", "/milosk", 'd');

    fs_create("user", "/sda", 'd');
    fs_create("user", "/ade", 'd');
    fs_create("user", "/sldsa", 'd');

    return 0;
}
