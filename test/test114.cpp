#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// Complicated test case with many writes reads etc

const size_t NUM_DIRECTORIES = 15;

int main(int argc, char* argv[]) {
    char* server;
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

    fs_create("ikovalch", "/my_dir", 'd');
    fs_delete("user1", "/dir4");
    fs_delete("ikovalch", "/dir1");

    for (size_t i = 0; i < NUM_DIRECTORIES; ++i) {
        std::string s = "/my_dir" + std::to_string(i);
        fs_create("ikovalch", s.c_str(), 'd');
    }

    return 0;
}