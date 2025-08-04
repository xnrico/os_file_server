#include <cassert>
#include <cstdlib>
#include <iostream>

#include "fs_client.h"

// complicated test case with many valid writes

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

    fs_create("hbzengin", "/dir", 'd');
    fs_create("hbzengin", "/dir/src", 'd');
    fs_create("xrico", "/lib", 'd');
    fs_create("xrico", "/lib/src", 'd');
    fs_create("hbzengin", "/dir/hbzengin.ikovalch.xrico.4", 'd');
    fs_create("hbzengin", "/dir/hbzengin.ikovalch.xrico.4/main.cpp", 'f');
    fs_create("hbzengin", "/dir/hbzengin.ikovalch.xrico.4/test100.cpp", 'f');
    const char* arg2 =
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "awwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww";

    fs_writeblock("hbzengin", "/dir/hbzengin.ikovalch.xrico.4/main.cpp", 0, (void*)arg2);
    fs_writeblock("hbzengin", "/dir/hbzengin.ikovalch.xrico.4/main.cpp", 1, (void*)arg2);

    fs_readblock("xrico", "/dir/hbzengin.ikovalch.xrico.4/main.cpp", 0, buffer);
    std::cout << buffer;

    fs_create("xrico", "/lib/src/my_proj.cpp", 'f');
    const char* arg4 =
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    for (size_t i = 0; i < FS_MAXFILEBLOCKS; ++i) {
        fs_readblock("xrico", "/lib/src/my_proj.cpp", i, buffer);
        std::cout << buffer;
        fs_writeblock("xrico", "/lib/src/my_proj.cpp", i, (void*)arg4);
        fs_readblock("hbzengin", "/dir/hbzengin.ikovalch.xrico.4/main.cpp", 0, buffer);
        std::cout << buffer;
        fs_readblock("xrico", "/lib/src/my_proj.cpp", i, buffer);
        std::cout << buffer;
    }

    fs_create("ikovalch", "/my_dir", 'd');
    fs_create("ikovalch", "/my_dir/has_another_dir", 'd');
    fs_create("ikovalch", "/my_dir/has_another_dir/which_has_another_dir", 'd');
    fs_create("ikovalch", "/my_dir/has_another_dir/which_has_another_dir/iaro.txt", 'f');
    fs_writeblock("hbzengin", "/my_dir/has_another_dir/which_has_another_dir/iaro.txt", 0, (void*)arg4);
    fs_readblock("hbzengin", "/my_dir/has_another_dir/which_has_another_dir/iaro.txt", 0, buffer);
    std::cout << buffer;
    fs_writeblock("ikovalch", "/my_dir/has_another_dir/which_has_another_dir/iaro.txt", 0, (void*)arg4);
    fs_readblock("ikovalch", "/my_dir/has_another_dir/which_has_another_dir/iaro.txt", 0, buffer);

    return 0;
}
