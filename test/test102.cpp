#include <cassert>
#include <cstdlib>
#include <iostream>

#include "fs_client.h"
#include "fs_param.h"
#include "fs_server.h"

int main(int argc, char* argv[]) {
    char* server;
    int server_port;

    char buffer[FS_BLOCKSIZE];

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    fs_create("hbzengin", "/myname.txt", 'f');
    const char* arg1 =
        "hasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnja"
        "hasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasadjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnja";
    for (size_t i = 0; i < FS_MAXFILEBLOCKS; ++i) {
        fs_writeblock("hbzengin", "/myname.txt", i, (void*)arg1);
    }
    for (size_t i = 0; i < FS_MAXFILEBLOCKS; ++i) {
        fs_readblock("hbzengin", "/myname.txt", i, buffer);
    }
    const char* arg =
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekreste";
    fs_delete("hbzengin", "/myname.txt");
    fs_create("ikovalch", "/yourname.txt", 'f');
    fs_writeblock("hbzengin", "/yourname.txt", 0, (void*)arg);
    const char* arg2 =
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "awwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww";
    fs_writeblock("hbzengin", "/totally_invalid_file/ashdada/invalid", 0, (void*)arg2);

    return 0;
}
