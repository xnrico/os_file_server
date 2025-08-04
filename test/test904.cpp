#include <cassert>
#include <cstdlib>
#include <cstring>  //strlen
#include <iostream>
#include <thread>

#include "fs_client.h"
#include "unistd.h"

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

void t1() {
    status = fs_readblock("hbzengin", "/eecs482/p1.txt", 0, readdata);
    printf("Status t1-1: %d\n", status);
}

void t2() {
    status = fs_create("hbzengin", "/eecs482/p2.txt", 'f');
    printf("Status t2-1: %d\n", status);
    status = fs_writeblock("hbzengin", "/eecs482/p2.txt", 0, writedata);
    printf("Status t2-2: %d\n", status);
}

void t3() {
    status = fs_readblock("hbzengin", "/eecs482/p1.txt", 0, readdata);
    printf("Status t3-1: %d\n", status);
}

void t4() {
    status = fs_readblock("hbzengin", "/eecs482/p2.txt", 0, readdata);
    printf("Status t4-1: %d\n", status);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cout << "error: usage: " << argv[0] << " <server> <serverPort>\n";
        exit(1);
    }
    server = argv[1];
    server_port = atoi(argv[2]);

    fs_clientinit(server, server_port);

    status = fs_create("hbzengin", "/eecs482", 'd');
    assert(!status);

    status = fs_create("hbzengin", "/eecs482/p1.txt", 'f');
    assert(!status);

    status = fs_writeblock("xrico", "/eecs482/p1.txt", 0, writedata);
    assert(status == -1);

    status = fs_writeblock("hbzengin", "/eecs482/p1.txt", 0, writedata);
    assert(!status);

    t1();
    t3();
    t2();
    t4();

    // std::thread th1(t1);
    // sleep(1);
    // std::thread th2(t2);
    // sleep(1);
    // std::thread th3(t3);
    // sleep(2);
    // std::thread th4(t4);

    // th2.join();
    // th1.join();
    // th4.join();
    // th3.join();

    return 0;
}