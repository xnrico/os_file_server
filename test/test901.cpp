#include <cassert>
#include <cstdlib>
#include <cstring>  //strlen
#include <iostream>

#include "fs_client.h"

int main(int argc, char *argv[]) {
    char *server;
    int server_port;

    char readdata[FS_BLOCKSIZE];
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

    status = fs_create("iaro", "/dir", 'd');
    assert(!status);

    status = fs_create("iaro", "/dir/paragraph.txt", 'f');
    assert(!status);

    status = fs_writeblock("iaro", "/dir/paragraph.txt", 0, writedata);
    assert(!status);

    status = fs_readblock("iaro", "/dir/paragraph.txt", 0, readdata);
    assert(!status);

    status = fs_readblock("iaro", "/dir/iaro/paragraph.txt", 0, readdata);
    assert(status == -1);

    // 59 should work
    printf("First\n");
    status = fs_create("xrico",  "/abcdefgabcdefgabcdefgabcdefgabcdefgabcdefgabcdefgabcdefghij",'d');
    assert(!status);

    // 60 should not work
    printf("First\n");
    status = fs_create("xrico",  "/abcdefgabcdefgabcdefgabcdefgabcdefgabcdefgabcdefgabcdefghijk",'d');
    assert(status == -1);

    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde",
              'd');
    assert(!status);

    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde",
              'd');
    assert(!status);

    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcde",
              'd');
    assert(!status);

    // 128 should work
    printf("Second\n");
    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcd",
              'd');
    assert(!status);

    // 129 should not work
    printf("Second\n");
    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde",
              'd');
    assert(status == -1);

    // 130 should not work
    printf("Second\n");
    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcdef",
              'd');
    assert(status == -1);

    // 131 should not work
    printf("Second\n");
    status = fs_create("xrico", 
              "/abcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcde/abcdeabcdeabcdeabcdeabcdeabcdeabcdefg",
              'd');
    assert(status == -1);

    // 9 should work
    printf("Third\n");
    status = fs_create("hbzenging", "/hb", 'd');
    assert(!status);

    // 10 should work
    printf("Third\n");
    status = fs_create("hbzenginge", "/hbz", 'd');
    assert(!status);

    // 11 should not work
    printf("Third\n");
    status = fs_create("hbzengingeg", "/hbzg", 'd');
    assert(status == -1);

    return 0;
}