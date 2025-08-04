#include <cassert>
#include <cstdlib>
#include <iostream>

#include "fs_client.h"

int main(int argc, char* argv[]) {
    char* server;
    int server_port;
    char readdata[FS_BLOCKSIZE];
    int status;

    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);
    const char* act =
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasan"
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasan"
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasan"
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasan"
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasanhasan"
        "hasanhasanhasanhasanhasanhasanhasanhasanhasanhasan";

    fs_clientinit(server, server_port);

    status = fs_create("user1", "/try", 'f');
    printf("User1 created '/try.txt' ");
    printf("%d\n", status);
    status = fs_create("user1", "/troll", 'd');
    printf("User1 created '/troll' ");
    printf("%d\n", status);
    status = fs_writeblock("user1", "/try", 0, (void*)act);
    printf("User1 wrote to '/try.txt': ");
    printf("%d\n", status);
    status = fs_readblock("user1", "/try", 0, readdata);
    printf("User1 Read from '/try.txt': ");
    std::cout << readdata;
    status = fs_create("user2", "/dirr", 'd');
    status = fs_create("user2", "/dirr/test.txt", 'f');
    status = fs_create("user2", "/dirr/testt", 'd');
    const char* act1 =
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekr"
        "eatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekrea"
        "tekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekrestekreatekreatekreatekreatekreste"
        "kreatekreatekreatekreatekreste";
    status = fs_writeblock("user2", "/dirr/test.txt", 0, (void*)act1);
    status = fs_create("user2", "/dirr/testt/test", 'd');
    status = fs_create("user2", "/dirr/testt/trick.jpg", 'f');
    // should delete 2 directories and file
    status = fs_delete("user2", "/dirr/testt");

    // code below supposed to give errors
    status = fs_readblock("user2", "/try.txt", 0, readdata);
    status = fs_writeblock("user1", "/dirr/test.txt", 1, (void*)act1);
}
