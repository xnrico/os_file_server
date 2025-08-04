#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include "fs_client.h"

// Extended test case with loops for multiple operations

const size_t NUM_FILES = 4;
const size_t NUM_FILE_BLOCKS = 7;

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

    fs_create("user1", "/dir", 'd');
    fs_create("user1", "/dir", 'd');
    fs_create("user1", "/dir", 'd');
    fs_create("user2", "/dir/proj", 'd');
    fs_create("user1", "/dir/proj", 'd');
    fs_create("user2", "/second-dir", 'd');
    fs_create("user2", "/second-dir/proj", 'd');
    const char* arg4 =
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
        fs_create("user1", s.c_str(), 'f');
    }

    for (size_t i = NUM_FILES; i < (NUM_FILES * 2); ++i) {
        std::string s = "/second-dir/proj" + std::to_string(i);
        fs_create("user2", s.c_str(), 'f');
    }

    fs_writeblock("hbzengin", "/dir/proj/file1", 0, (void*)arg4);
    fs_writeblock("ikovalch", "/dir/proj/file65", 0, (void*)arg4);

    for (size_t i = 0; i < NUM_FILES; ++i) {
        std::string s = "/dir/proj/file" + std::to_string(i);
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
            fs_writeblock("user1", s.c_str(), j, (void*)content.c_str());
        }
    }

    for (size_t i = NUM_FILES; i < (NUM_FILES * 2); ++i) {
        std::string s = "/second-dir/proj" + std::to_string(i);
        std::string to_delete = "/dir/proj/file" + std::to_string(i - NUM_FILES);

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
            fs_writeblock("user2", s.c_str(), j, (void*)content.c_str());
            fs_readblock("user1", to_delete.c_str(), 0, buffer);
            std::cout << buffer;
            fs_readblock("user1", to_delete.c_str(), 1, buffer);
            std::cout << buffer;
            fs_delete("user1", to_delete.c_str());
            fs_readblock("user1", to_delete.c_str(), 0, buffer);
            std::cout << buffer;
            fs_readblock("user1", to_delete.c_str(), 1, buffer);
            std::cout << buffer;
        }
    }

    fs_create("user1", "/dir/proj/file1", 'f');
    fs_create("user1", "/dir/proj/file1", 'f');
    fs_readblock("user1", "/dir/proj/file1", 0, buffer);
    std::cout << buffer;
    const char* arg2 =
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

    fs_writeblock("user1", "/dir/proj/file1", 0, (void*)arg2);
    fs_readblock("user1", "/dir/proj/file1", 0, buffer);
    std::cout << buffer;

    for (size_t i = NUM_FILES; i < (NUM_FILES * 2); ++i) {
        std::string s = "/second-dir/proj" + std::to_string(i);

        for (size_t j = 0; j < NUM_FILE_BLOCKS; ++j) {
            fs_readblock("user2", s.c_str(), j, buffer);
            std::cout << buffer;
        }
        fs_delete("user2", s.c_str());
        fs_readblock("user2", s.c_str(), 0, buffer);
        fs_create("user2", s.c_str(), 'f');
        fs_writeblock("user2", s.c_str(), 0, (void*)arg2);
        fs_readblock("user2", s.c_str(), 0, buffer);
        std::cout << buffer;
        fs_delete("user2", s.c_str());
    }

    return 0;
}