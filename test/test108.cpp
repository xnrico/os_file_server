#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// Extended test case with loops for multiple operations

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

    // char filename[50];  // use sprintf to modify arr easily
    const int NUM_FILES = 10;

    fs_create("user", "/large_test", 'd');

    std::string filename;
    for (int i = 0; i < NUM_FILES; ++i) {
        filename = "/large_test/subdir" + std::to_string(i);
        fs_create("user", filename.c_str(), 'd');

        for (int j = 0; j < NUM_FILES; ++j) {
            filename = "/large_test/subdir" + std::to_string(i);
            +"/file" + std::to_string(j) + ".txt";

            fs_create("user", filename.c_str(), 'f');

            std::string file_content =
                "HELLO MY CONTENT IS " + std::to_string(i) + " " + std::to_string(j) +
                "AhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaaha"+
                "haahahahaaAhaahasdasdhaahasdadasdahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahaha"+
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaah"+
                "ahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahadsasahahaaAhaahahasdasdasdadadaahahahaaAhaahahaa"+
                "hahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahaha"+
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaa";
            fs_writeblock("user", filename.c_str(), 0, (void *) file_content.c_str());
        }
    }

    for (int i = 0; i < NUM_FILES; ++i) {
        for (int j = 0; j < NUM_FILES; ++j) {
            filename = "/large_test/subdir" + std::to_string(i) + "/file" + std::to_string(j);
            fs_readblock("user", filename.c_str(), 0, buffer);
            std::cout << buffer;
        }
    }

    for (int i = 0; i < NUM_FILES; ++i) {
        for (int j = 0; j < NUM_FILES; ++j) {
            filename = "/large_test/subdir" + std::to_string(i) + "/file" + std::to_string(j);
            fs_delete("user", filename.c_str());
        }
        filename = "/large_test/subdir" + std::to_string(i);
        fs_delete("user", filename.c_str());
    }

    fs_delete("user", "/large_test");

    return 0;
}