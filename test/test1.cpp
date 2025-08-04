#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// Complicated test case with many writes reads etc

// const size_t NUM_FILES = 4;
// const size_t NUM_FILE_BLOCKS = 4;

int main(int argc, char* argv[]) {
    char* server;
    int server_port;
    int status;

    const char* act =
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii"
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii"
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii"
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii"
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii";

    char buffer[FS_BLOCKSIZE];
    buffer[0] = '\0';

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    /* FS_CREATE */

    fs_create("user1", "/dir/", 'd');

    // for user 1 xrico
    status = fs_create("xrico", "/", 'd');
    assert(status == -1);
    status = fs_create("xrico", "/", 'f');
    assert(status == -1);
    // status = fs_create("xrico", "/xrico", 'x');
    // assert(status == -1);
    // status = fs_create("xrico", "/xrico", '?');
    // assert(status == -1);

    status = fs_create("xrico", "/xrico", 'd');
    assert(status == 0);
    status = fs_create("xrico", "/xrico", 'd');
    assert(status == -1);
    status = fs_create("xrico", "/xrico", 'f');
    assert(status == -1);
    status = fs_create("xrico", "/xrico/car1", 'd');
    assert(status == 0);
    status = fs_create("xrico", "/xrico/car2", 'd');
    assert(status == 0);
    status = fs_create("xrico", "/xrico/car1/wheel1", 'f');
    assert(status == 0);
    status = fs_create("xrico", "/xrico/car1/wheel2", 'f');
    assert(status == 0);

    /* FS_WRITE */
    status = fs_writeblock("xrico", "/xrico/car1", 0, (void*)act);
    assert(status == -1);
    status = fs_writeblock("xrico", "/xrico/car1/wheel1", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("xrico", "/xrico/car1/wheel2", 1, (void*)act);
    assert(status == -1);
    status = fs_writeblock("xrico", "/xrico/car1/wheel2", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("xrico", "/xrico/car1/wheel2", 1, (void*)act);
    assert(status == 0);
    status = fs_writeblock("xrico", "/xrico/car1/wheel2", 0, (void*)act);
    assert(status == 0);

    // DELETE Test
    status = fs_delete("xrico", "/");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico");
    assert(status == -1);

    status = fs_delete("xrico", "xrico");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico/car2");
    assert(status == 0);

    status = fs_delete("xrico", "/xrico/car1");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico/car1/wheel3");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico/car1/wheel2");
    assert(status == 0);

    status = fs_delete("xrico", "/xrico/car1/wheel1");
    assert(status == 0);

    status = fs_delete("xrico", "/xrico/car1/wheel0");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico/car1");
    assert(status == 0);

    status = fs_delete("xrico", "/xrico/car1");
    assert(status == -1);

    status = fs_delete("xrico", "/xrico");
    assert(status == 0);

    status = fs_delete("xrico", "/xri");
    assert(status == -1);

    status = fs_delete("xrico", "/");
    assert(status == -1);

    return 0;
}