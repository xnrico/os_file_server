#include <cassert>
#include <cstdlib>
#include <cstring>  //strlen
#include <iostream>

#include "fs_client.h"

int main(int argc, char *argv[]) {
    char *server;
    int server_port;
    int status;
    
    const char *writedata =
        "We hold these truths to be self-evident, that all men are created equal, that they are endowed by their "
        "Creator with certain unalienable Rights, that among these are Life, Liberty and the pursuit of Happiness. -- "
        "That to secure these rights, Governments are instituted among Men, deriving their just powers from the "
        "consent of the governed, -- That whenever any Form of Government becomes destructive of these ends, it is the "
        "Right of the People to alter or to abolish it, and to institute new Government, laying its foundation on such "
        "principles and organizing its powers in such form, as to them shall seem most likely to effect their Safety "
        "and Happiness.";

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    status = fs_create("xrico", "/482", 'd');
    assert(!status);

    status = fs_create("xrico", "/482/p1.txt", 'f');
    assert(!status);

    status = fs_create("hbzengin", "/441", 'd');
    assert(!status);

    status = fs_create("hbzengin", "/441/hw1.txt", 'f');
    assert(!status);

    // unowned
    status = fs_writeblock("xrico", "/441/hw1.txt", 0, writedata);
    assert(status == -1);

    // not a file
    status = fs_writeblock("hbzengin", "/441", 0, writedata);
    assert(status == -1);

    // unowned and not a file
    status = fs_writeblock("iaro", "/482", 0, writedata);
    assert(status == -1);

    // over by 1 block
    status = fs_writeblock("xrico", "/482/p1.txt", 1, writedata);
    assert(status == -1);

    // over by 2 blocks
    status = fs_writeblock("xrico", "/482/p1.txt", 2, writedata);
    assert(status == -1);

    // write all blocks
    for (size_t i = 0; i < FS_MAXFILEBLOCKS; ++i) {
        status = fs_writeblock("xrico", "/482/p1.txt", i, writedata);
        assert(!status);
    }

    // over by 1 block GOOD now
    status = fs_writeblock("xrico", "/482/p1.txt", 1, writedata);
    assert(!status);

    // over by 2 blocks GOOD now
    status = fs_writeblock("xrico", "/482/p1.txt", 2, writedata);
    assert(!status);

    // over MAX BLOCKS
    status = fs_writeblock("xrico", "/482/p1.txt", 150, writedata);
    assert(status == -1);

    // over MAX BLOCKS
    status = fs_writeblock("xrico", "/482/p1.txt", FS_MAXFILEBLOCKS, writedata);
    assert(status == -1);

    return 0;
}