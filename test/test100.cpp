#include <cassert>
#include <cstdlib>
#include <iostream>

#include "fs_client.h"

int main(int argc, char *argv[]) {
    char *server;
    int server_port;

    char buffer[FS_BLOCKSIZE];

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    assert(!fs_create("user1", "/dir", 'd'));

    assert(!fs_create("user1", "/dir/file", 'f'));

    // should be -1
    assert(fs_create("user1", "/dir/file/hasan/zengin", 'f'));

    assert(!fs_create("user2", "/my_folder", 'd'));
    const char *arg =
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekreste";
    for (size_t i = 0; i < 100; ++i) {
        std::string path = "/my_folder/" + std::to_string(i);
        assert(fs_create("user1", path.c_str(), 'f'));
        assert(fs_writeblock("user1", path.c_str(), 0, (void *)arg));
        assert(fs_readblock("user1", path.c_str(), 1, buffer));
        assert(fs_readblock("user2", path.c_str(), 0, buffer));
        assert(fs_readblock("user1", path.c_str(), 0, buffer));
        std::cout << buffer;
    }

    for (size_t i = 0; i < 50; ++i) {
        std::string path = "/my_folder/" + std::to_string(i);
        assert(fs_delete("user1", path.c_str()));
    }
    const char *arg1 =
        "hasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnja"
        "hasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasadjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnj"
        "ahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnjahasdjnadnja";
    for (size_t i = 50; i < 100; ++i) {
        std::string path = "/my_folder/" + std::to_string(i);
        assert(fs_readblock("user1", path.c_str(), 0, buffer));
        std::cout << buffer;
        assert(fs_writeblock("user1", path.c_str(), 0, (void *)arg1));
        assert(fs_readblock("user1", path.c_str(), 0, buffer));
        std::cout << buffer;
    }

    return 0;
}