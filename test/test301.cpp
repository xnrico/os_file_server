#include <cassert>
#include <cstdlib>
#include <cstring>  //strlen
#include <iostream>

#include "fs_client.h"

const size_t NUM_BLOCKS_TO_WRITE_TO = 20;

int main(int argc, char *argv[]) {
    char *server;
    int server_port;

    char readdata[FS_BLOCKSIZE];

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

    fs_create("user1", "/dir", 'd');
    fs_create("user2", "/dir", 'd');
    fs_create("user1", "/dir/dir", 'd');
    fs_create("user1", "/dir/dir/dir", 'd');
    fs_create("user2", "/dir/dir/main.txt", 'f');
    fs_create("user1", "/dir/dir/main.txt", 'f');

    fs_writeblock("user1", "/dir/dir/main.txt", 0, writedata);
    fs_writeblock("user1", "/dir/dir/main.txt", 2, writedata);
    fs_writeblock("user1", "/dir/dir/main.txt", 1, writedata);
    fs_writeblock("user1", "/dir/dir/main.txt", 2, writedata);

    fs_readblock("user1", "/dir/dir/main.txt", 0, readdata);
    std::cout << "Block 0: \n";
    std::cout << readdata;
    std::cout << "Block 1: \n";
    fs_readblock("user1", "/dir/dir/main.txt", 1, readdata);
    std::cout << readdata;
    std::cout << "Block 2: \n";
    fs_readblock("user1", "/dir/dir/main.txt", 2, readdata);
    std::cout << readdata;

    for (size_t i = 0; i < NUM_BLOCKS_TO_WRITE_TO; ++i) {
        std::string block_to_write_to = "/dir/dir/test" + std::to_string(i) + ".txt";
        fs_create("user1", block_to_write_to.c_str(), 'f');
        fs_writeblock("user1", block_to_write_to.c_str(), 0, writedata);
        fs_writeblock("user1", block_to_write_to.c_str(), 1, writedata);
    }

    for (size_t i = 0; i < (NUM_BLOCKS_TO_WRITE_TO / 2); ++i) {
        std::string block_to_write_to = "/dir/dir/test" + std::to_string(i) + ".txt";
        fs_delete("user1", block_to_write_to.c_str());
    }

    return 0;
}