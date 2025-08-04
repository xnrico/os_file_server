#include <cassert>
#include <cstdlib>
#include <iostream>

#include "fs_client.h"

// test invalid inputs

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

    fs_create("hbzengin", "/dir", 'd');
    const char *arg4 =
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

    fs_writeblock("hbzengin", "/wrong_path/non-existent.txt", 0, (void *)arg4);
    fs_readblock("hbzengin", "/dir/wrong.txt", 0, buffer);
    std::cout << buffer;

    const char *very_long_username = "aaaasdasaaaaaa";
    fs_create(very_long_username, "/dir", 'd');

    const char *very_long_filename =
        "/aaaaaaaaasasdasdsadasdasdasdasdasdasfasdasdasfasdasdfasrfasdasdasdasfasfasdasdasdasdasdasdasdasdafsasdfasdafa"
        "sfasdasdasd";
    fs_create("hbzengin", very_long_filename, 'd');

    fs_create("hbzengin", "/dir", 'd');
    fs_create("hbzengin", "/dir/dir", 'd');
    fs_create("hbzengin", "/dir/dir/dir", 'd');
    fs_create("hbzengin", "/dir/dir/dir/dir", 'd');
    fs_create("hbzengin", "/dir/dir/dir/dir/hasanberkzengin", 'd');
    fs_create("hbzengin", "/dir/dir/dir/dir/hasanberkzengin/asdasfazamazquequezayraz", 'd');
    fs_create("hbzengin", "/dir/dir/dir/dir/hasanberkzengin/asdasfazamazquequezayraz/hasafazbazamazquequezayraz", 'd');
    fs_create("hbzengin",
              "/dir/dir/dir/dir/hasanberkzengin/asdasfazamazquequezayraz/hasafazbazamazquequezayraz/"
              "hasafazbazamazquequezayraz",
              'd');
    fs_create("hbzengin",
              "/dir/dir/dir/dir/hasanberkzengin/asdasfazamazquequezayraz/hasafazbazamazquequezayraz/"
              "hasafazbazamazquequezayraz/hasafazbazamazquequezayraz",
              'd');

    fs_create("hbzengin", "/dir/dir/dir/dir/hasanberkzengin/hasan.txt", 'f');
    fs_writeblock("hbzengin", "/dir/dir/dir/dir/hasanberkzengin/hasan.txt", 0, (void *)arg4);

    return 0;
}
