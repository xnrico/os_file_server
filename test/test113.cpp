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

    // for user 1
    fs_create("user1", "/user1", 'd');
    fs_create("user1", "/user1/proj1", 'd');
    fs_create("user1", "/user1/proj2", 'd');
    fs_create("user1", "/user1/proj3", 'd');
    fs_create("user1", "/user1/proj4", 'd');
    fs_create("user1", "/user1/proj1/main.cpp", 'f');
    fs_create("user1", "/user1/proj2/main.cpp", 'f');
    fs_create("user1", "/user1/proj3/utils.cpp", 'f');

    // for user 2
    fs_create("user2", "/user2-1", 'd');
    fs_create("user2", "/user2-2", 'd');
    fs_create("user2", "/user2-1/proj1", 'd');
    fs_create("user2", "/user2-1/proj2", 'd');
    fs_create("user2", "/user2-2/proj1", 'd');
    fs_create("user2", "/user2-2/proj2", 'd');
    fs_create("user2", "/user2-1/proj1/main.cpp", 'f');
    fs_create("user2", "/user2-2/proj1/main.cpp", 'f');

    // for user 3
    fs_create("user3", "/gaming", 'd');
    fs_create("user3", "/gaming/league.exe", 'f');

    // for user 4
    fs_create("user4", "/my_file.txt", 'f');

    // illegal deletes
    fs_delete("user4", "/user1");
    fs_delete("user2", "/my_file.txt");

    // deleting non-empty dir
    fs_delete("user3", "/gaming");
    const char* act =
        "testestetestestetestestetestestetestestetestestetestestetestestttestestetestestetestestetestestetestestetestes"
        "tetestestetestestttestestetestestetestestetestestetestestetestestetestestetestestttestestetestestetestestetest"
        "estetestestetestestetestestetestestttestestetestestetestestetestestetestestetestestetestestetestestttestestete"
        "stestetestestetestestetestestetestestetestestetestestttestestetestestetestestetestestetestestetestestetesteste"
        "testestttestestetestestetestestetestestetestestetestestetestestetestestt";
    /* FS_WRITE */
    int status = fs_writeblock("user3", "/gaming/league.exe", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("user3", "/gaming/league.exe", 1, (void*)act);
    assert(status == 0);
    // It closes here, on writeblock 2, why?
    status = fs_writeblock("user3", "/gaming/league.exe", 2, (void*)act);
    assert(status == 0);
    const char* act1 =
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste";
    status = fs_writeblock("user3", "/gaming/league.exe", 3, (void*)act1);
    assert(status == 0);
    status = fs_writeblock("user3", "/gaming/league.exe", 2, (void*)act1);
    assert(status == 0);
    status = fs_writeblock("user3", "/gaming/league.exe", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("user3", "/gaming/league.exe", 10, (void*)act1);
    assert(status == -1);
    // writing to a wrong namespace (should not work)
    status = fs_writeblock("user3", "gaming", 0, "writing to a directory!");
    assert(status == -1);
    status = fs_writeblock("user3", "gaming", 1, "still writing to a directory!");
    assert(status == -1);
    // writing to directory, shouldn't be allowed
    status = fs_writeblock("user3", "/gaming", 0, "writing to a directory!");
    assert(status == -1);
    status = fs_writeblock("user3", "/gaming", 1, "still writing to a directory!");
    assert(status == -1);
    // writing to another user's dir (should not work)
    status = fs_writeblock("user3", "/user1", 0, (void*)act1);
    assert(status == -1);
    status = fs_writeblock("user3", "/user1/proj1", 0, (void*)act);
    assert(status == -1);

    // writing to another user's file (should not work)
    status = fs_writeblock("user3", "/user2-1/proj1/main.cpp", 0, (void*)act);
    assert(status == -1);
    status = fs_writeblock("user3", "/user2-1/proj1/main.cpp", 1, (void*)act1);
    assert(status == -1);

    // user2 writes now
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 0, (void*)act);
    assert(status == 0);
    std::cout << buffer;
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 1, (void*)act1);
    assert(status == 0);
    std::cout << buffer;

    // real writes by user 2
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 1, (void*)act1);
    assert(status == 0);
    // user2 should see changes
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 0, (void*)act);
    assert(status == 0);
    std::cout << buffer;
    status = fs_writeblock("user2", "/user2-1/proj1/main.cpp", 1, (void*)act1);
    assert(status == 0);
    std::cout << buffer;

    // user4 writes to their own file
    status = fs_writeblock("user4", "/my_file.txt", 0, (void*)act);
    assert(status == 0);
    // user1 shouldn't be able to access
    status = fs_readblock("user1", "/my_file.txt", 0, buffer);
    assert(status == -1);
    std::cout << buffer;
    // user4 should be able to see changes
    fs_readblock("user4", "/my_file.txt", 0, buffer);
    std::cout << buffer;
    // however, user4 shouldn't be able to fetch later pages
    fs_readblock("user4", "/my_file.txt", 4, buffer);
    std::cout << buffer;

    // user4 is done so deletes their file
    fs_delete("user4", "my_file.txt");

    // user2 now tries reading from and writing to it
    fs_readblock("user2", "my_file.txt", 0, buffer);
    std::cout << buffer;
    status = fs_writeblock("user2", "my_file.txt", 0, (void*)act);
    assert(status == -1);
    fs_readblock("user2", "my_file.txt", 0, buffer);
    std::cout << buffer;

    // now user2 creates another file with the same name, after user4 deleted it
    fs_create("user2", "my_file.txt", 'f');
    // user2 now tries reading from and writing to it (these are allowed, reading an empty block too)
    fs_readblock("user2", "my_file.txt", 0, buffer);
    std::cout << buffer;
    status = fs_writeblock("user2", "my_file.txt", 0, (void*)act1);
    assert(status == -1);
    fs_readblock("user2", "my_file.txt", 0, buffer);
    std::cout << buffer;

    // user1 writes a little bit to their files
    fs_create("user1", "/another-folder", 'd');
    fs_create("user1", "/user1/proj1/another-dir", 'd');
    // try creating again, should be invalid
    fs_create("user1", "/user1/proj1/another-dir", 'd');
    // create real file
    fs_create("user1", "/user1/proj1/tests.cpp", 'f');
    // try creating again, should be invalid
    fs_create("user1", "/user1/proj1/tests.cpp", 'f');

    status = fs_writeblock("user1", "/user1/proj1/tests.cpp", 0, (void*)act);
    assert(status == 0);
    status = fs_writeblock("user1", "/user1/proj1/tests.cpp", 1, (void*)act1);
    assert(status == 0);
    status = fs_writeblock("user1", "/user1/proj1/tests.cpp", 14, (void*)act);
    assert(status == -1);
    status = fs_writeblock("user1", "/user1/proj1/tests.cpp", 0, (void*)act1);
    assert(status == 0);
    status = fs_writeblock("user1", "/user1/proj1/main.cpp", 0, (void*)act1);
    assert(status == 0);
    status = fs_writeblock("user1", "/user1/proj2/main.cpp", 0, (void*)act1);
    assert(status == 0);

    fs_readblock("user2", "/user1/proj2/main.cpp", 0, buffer);
    std::cout << buffer;
    fs_readblock("user1", "/user1/proj2/main.cpp", 0, buffer);
    std::cout << buffer;

    // delete all user files,
    fs_delete("user1", "/user1/proj1/tests.cpp");
    fs_delete("user1", "/user1/proj1/another-dir");
    fs_delete("user1", "/another-folder");
    fs_delete("user1", "/user1/proj3/utils.cpp");
    fs_delete("user1", "/user1/proj2/main.cpp");
    fs_delete("user1", "/user1/proj1/main.cpp");
    fs_delete("user1", "/user1/proj4");
    fs_delete("user1", "/user1/proj3");
    fs_delete("user1", "/user1/proj1");
    fs_delete("user1", "/user1/proj2");
    fs_delete("user1", "/user1");

    // now another user some of these back, for example one old dir as file this time!
    fs_create("darkwarro", "/user1", 'f');
    fs_readblock("darkwarro", "/user1", 0, buffer);
    std::cout << buffer;
    status = fs_writeblock("darkwarro", "/user1", 1, (void*)act1);
    assert(status == -1);
    fs_readblock("darkwarro", "/user1", 0, buffer);
    std::cout << buffer;

    // some more valid/invalid deletes
    // fs_create("user2", "/user2-1/proj1", 'd');
    // fs_create("user2", "/user2-1/proj2", 'd');
    // fs_create("user2", "/user2-2/proj1", 'd');
    // fs_create("user2", "/user2-2/proj2", 'd');
    fs_delete("user2", "/user2-1");
    fs_delete("user2", "/user2-2");
    fs_delete("user2", "/user2-1/proj1");
    fs_delete("user2", "/user2-1/proj2");
    fs_delete("user2", "/user2-2/proj1");
    fs_delete("user2", "/user2-2/proj2");
    fs_delete("user2", "/user2-1/proj1/main.cpp");
    fs_delete("user2", "/user2-2/proj1/main.cpp");
    fs_delete("user2", "/user2-1/proj1");
    fs_delete("user2", "/user2-1/proj2");
    fs_delete("user2", "/user2-2/proj1");
    fs_delete("user2", "/user2-2/proj2");
    fs_delete("user2", "/user2-1");
    fs_delete("user2", "/user2-2");

    return 0;
}