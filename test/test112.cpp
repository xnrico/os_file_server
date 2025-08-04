#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// Disallowed write pattern test

const size_t NUM_FILES = 4;
const size_t NUM_FILE_BLOCKS = 6;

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

    fs_create("user1", "/dir", 'd');
    fs_create("user1", "/dir", 'd');
    fs_create("user1", "/dir", 'd');
    fs_create("user2", "/dir/proj", 'd');
    fs_create("user1", "/dir/proj", 'd');
    fs_create("user2", "/second-dir", 'd');
    fs_create("user2", "/second-dir/proj", 'd');
    fs_delete("user2", "/dir/proj");
    fs_delete("user2", "/dir");
    fs_delete("user1", "/second-dir");

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
        fs_create("user1", s.c_str(), 'f');
    }

    for (size_t i = NUM_FILES; i < (NUM_FILES * 2); ++i) {
        std::string s = "/second-dir/proj" + std::to_string(i);
        fs_create("user2", s.c_str(), 'f');
    }
    const char *arg2 =
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "awwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
        "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww";

    fs_writeblock("hbzengin", "/dir/proj/file1", 0, (void *)arg2);
    fs_writeblock("ikovalch", "/dir/proj/file65", 0, (void *)arg2);

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
        // testing invalid writes
        for (size_t j = 3; j < NUM_FILE_BLOCKS; ++j) {
            std::string content =
                "content for block " + std::to_string(j) +
                "AhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaah"
                "a" +
                "haahahahaaAhaahasdasdhaahasdadasdahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahah"
                "a" +
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaa"
                "h" +
                "ahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahadsasahahaaAhaahahasdasdasdadadaahahahaaAhaahaha"
                "a" +
                "hahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahah"
                "a" +
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaa";
            fs_writeblock("user1", s.c_str(), j, (void *)content.c_str());
            fs_readblock("user1", s.c_str(), j, buffer);
            std::cout << "the data in the bufer is: \n";
            std::cout << buffer;
        }
    }

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
        // testing valid writes
        for (size_t j = 0; j < NUM_FILE_BLOCKS; ++j) {
            std::string content =
                "content for block " + std::to_string(j) +
                "AhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaah"
                "a" +
                "haahahahaaAhaahasdasdhaahasdadasdahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahah"
                "a" +
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaa"
                "h" +
                "ahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahadsasahahaaAhaahahasdasdasdadadaahahahaaAhaahaha"
                "a" +
                "hahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahah"
                "a" +
                "aAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaahahaahahahaaAhaa";
            fs_writeblock("user1", s.c_str(), j, (void *)content.c_str());
            fs_readblock("user1", s.c_str(), j, buffer);
            std::cout << buffer;
        }
    }

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
        // testing invalid writes
        for (size_t j = 0; j < NUM_FILE_BLOCKS; ++j) {
            fs_writeblock("user2", s.c_str(), j, (void *)arg2);
        }
    }

    return 0;
}