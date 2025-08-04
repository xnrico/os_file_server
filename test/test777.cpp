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

    fs_create("user1", "/try", 'd');
    fs_create("user1", "/try/lib", 'd');
    fs_create("user1", "/try/lic", 'd');
    fs_create("user1", "/try/lid", 'd');
    fs_create("user1", "/try/lie", 'd');
    fs_create("user1", "/try/lif", 'd');
    fs_create("user1", "/try/srd", 'd');
    fs_create("user1", "/try/sre", 'd');
    fs_create("user1", "/try/srf", 'd');
    fs_create("user1", "/try/srg", 'd');
    fs_create("user1", "/try/srh", 'd');

    for (size_t i = 0; i < 5; i++) {
        std::string outer = (std::string("/try/folder") + std::to_string(i));
        fs_create("user1", outer.c_str(), 'd');

        for (size_t j = 0; j < 725; j++) {
            std::string inner = outer + "/sub" + std::to_string(j);
            fs_create("user1", inner.c_str(), 'd');
        }
    }

    return 0;
}
