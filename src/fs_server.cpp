#include "fs_server.h"

#include <arpa/inet.h>   // htons(), ntohs()
#include <netdb.h>       // gethostbyname(), struct hostent
#include <netinet/in.h>  // struct sockaddr_in
#include <stdio.h>       // printf(), perror()
#include <stdlib.h>      // atoi()
#include <string.h>      // memcpy()
#include <sys/socket.h>  // socket(), bind(), listen(), accept(), send(), recv()
#include <sys/types.h>
#include <sys/types.h>  // Some Types
#include <unistd.h>     // close()

#include <boost/thread.hpp>
#include <cassert>  // assert()
#include <cstdint>
#include <cstring>  //strlen
#include <memory>
#include <queue>
#include <set>
#include <sstream>  // String Stream
#include <string>   // String
#include <unordered_map>
#include <vector>  // Vector

#include "fs_param.h"

#define MAX_MESSAGE_SIZE (13 + 1 + FS_MAXUSERNAME + 1 + FS_MAXPATHNAME + 1 + 3 + 1 + FS_BLOCKSIZE)  // 670
#define NUM_DIRENTRY_PER_DISK_BLOCK 8
#define QUEUE_SIZE 30  // Listening Queue Size per Spec

enum operation { FS_NOOP, FS_READBLOCK, FS_WRITEBLOCK, FS_CREATE, FS_DELETE };

typedef struct sockaddr_in sockaddr_in_t;
typedef struct sockaddr sockaddr_t;
typedef struct sockaddr_storage sockaddr_storage_t;

typedef struct fs_operation_t {
    operation op = FS_NOOP;
    std::string username = "";
    std::string pathname = "";
    int16_t block = 0;
    char type = '\0';
    void* data = nullptr;
} fs_operation_t;

int handle_connection(int);
void initialize_filesystem();
void print(const std::string&, bool);  // Replaces Cout and handles cout_lock for debug messages printing
int end_transaction(int, fs_operation_t&);
int send_message(const int, const char*, ssize_t);
int start_server(int& sockfd, int& port, sockaddr_in_t& addr);
int make_server_sockaddr(sockaddr_in_t* addr, int port);
int get_port_number(const int sockfd);
int parse_msg(int connectionfd, fs_operation_t& new_op);

boost::shared_mutex internal_mutex;  // mutex for internal state
std::unordered_map<uint32_t, std::unique_ptr<boost::shared_mutex>> lock_map;
std::set<uint32_t> empty_disk_blocks;
std::vector<bool> diskblock_exists(FS_DISKSIZE, false);

/**
 * Make a server sockaddr given a port.
 * Parameters:
 *		addr: 	The sockaddr to modify (this is a C-style function).
 *		port: 	The port on which to listen for incoming connections.
 * Returns:
 *		0 on success, -1 on failure.
 * Example:
 *		struct sockaddr_in server;
 *		int err = make_server_sockaddr(&server, 8888);
 */
int make_server_sockaddr(sockaddr_in_t* addr, int port) {
    // Step (1): specify socket family.
    // This is an internet socket.
    addr->sin_family = AF_INET;

    // Step (2): specify socket address (hostname).
    // The socket will be a server, so it will only be listening.
    // Let the OS map it to the correct address.
    addr->sin_addr.s_addr = INADDR_ANY;

    // Step (3): Set the port value.
    // If port is 0, the OS will choose the port for us.
    // Use htons to convert from local byte order to network byte order.
    addr->sin_port = htons(port);

    return 0;
}

/**
 * Return the port number assigned to a socket.
 *
 * Parameters:
 * 		sockfd:	File descriptor of a socket
 *
 * Returns:
 *		The port number of the socket, or -1 on failure.
 */

int get_port_number(const int sockfd) {
    sockaddr_in_t tmp_addr;
    socklen_t length = sizeof(tmp_addr);
    if (getsockname(sockfd, (sockaddr_t*)&tmp_addr, &length) == -1) {
        perror("Error getting port of socket");
        return -1;
    }
    // Use ntohs to convert from network byte order to host byte order.
    return ntohs(tmp_addr.sin_port);
}

/**
 * Starts a server
 *
 * Parameters:
 *		port: 		The port on which to listen for incoming connections.
 *		queue_size: 	Size of the listen() queue
 * Returns:
 *		-1 on failure, does not return on success.
 */
int start_server(int& sockfd, int& port, sockaddr_in_t& addr) {
    // (1) Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
    if (sockfd == -1) {
        perror("Error opening stream socket");
        return -1;
    }

    // (2) Set the "reuse port" socket option
    int yesval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yesval, sizeof(yesval)) == -1) {
        perror("Error setting socket options");
        return -1;
    }

    // (3) Create a sockaddr_in struct (addr) for the proper port and bind() to it.
    if (make_server_sockaddr(&addr, port) == -1) {
        return -1;
    }

    // (3b) Bind to the port.
    if (bind(sockfd, (sockaddr_t*)&addr, sizeof(addr)) == -1) {
        perror("Error binding stream socket");
        return -1;
    }

    // (3c) Detect which port was chosen.
    port = get_port_number(sockfd);

    // (4) Begin listening for incoming connections.
    if (listen(sockfd, QUEUE_SIZE) == -1) {
        perror("Error listening");
        return -1;
    }

    return 0;
}

int send_message(const int fd, const char* msg, ssize_t length) {
    size_t total_bytes_sent = 0;
    do {
        int bytes_sent = 0;
        if ((bytes_sent = send(fd, msg + total_bytes_sent, length - total_bytes_sent, MSG_NOSIGNAL)) == -1) {
            return -1;
        }
        total_bytes_sent += bytes_sent;
    } while ((ssize_t)total_bytes_sent < length);

    return 0;
}

int parse_msg(int connectionfd, fs_operation_t& new_op) {
    assert(new_op.op == FS_NOOP);

    // (1) Receive message from client.
    char msg[MAX_MESSAGE_SIZE];
    memset(msg, 0, sizeof(msg));

    // Call recv() enough times to consume all the data the client sends.
    ssize_t recvd = 0;
    ssize_t rval;
    do {
        // Receive as many additional bytes as we can in one call to recv()
        // (while not exceeding MAX_MESSAGE_SIZE bytes in total).
        rval = recv(connectionfd, msg + recvd, MAX_MESSAGE_SIZE - recvd, 0);

        if (rval == -1) {
            perror("Error reading stream message");
            free(new_op.data);
            return -1;
        }

        if ((recvd += rval) > MAX_MESSAGE_SIZE) {
            perror("Message Invalid: Too long");
            free(new_op.data);
            return -1;
        }
        // This happens when we are in the end of everything for read, create, delete
        // if write block, it could be the end of first initial message what
        // if we recieve all request and a little of data then we would skip through this
        const char* needle = "\0";
        char* result = strstr(msg, needle);

        if (result != nullptr) {  // End of C-String Command Section

            char* data_buf = (char*)malloc(sizeof(char) * FS_BLOCKSIZE);
            assert(data_buf != nullptr);
            uint8_t ones[FS_BLOCKSIZE] = {0xFF};  // Temp Test

            std::istringstream iss(msg);
            std::string arg0, arg1, arg2, arg3;

            char command = msg[3];

            iss >> arg0 >> arg1 >> arg2;

            if (arg0 != "FS_READBLOCK" && arg0 != "FS_WRITEBLOCK" && arg0 != "FS_CREATE" && arg0 != "FS_DELETE") {
                perror("Invalid Command");
                free(new_op.data);
                return -1;
            }

            switch (command) {
                case 'R': {  // FS_READBLOCK <username> <pathname> <block><NULL>
                    iss >> arg3;
                    memcpy(data_buf, ones, sizeof(ones));  // Temporary Test

                    new_op.op = FS_READBLOCK;
                    new_op.username = arg1;
                    new_op.pathname = arg2;
                    new_op.block = (int16_t)stoi(arg3);

                    if (new_op.block >= (int16_t)FS_MAXFILEBLOCKS || new_op.block < 0) {
                        perror("Invalid Block");
                        return -1;
                    }

                    std::string s = "FS_READBLOCK " + arg1 + " " + arg2 + " " + arg3;
                    if (strcmp(s.c_str(), msg) != 0) {
                        // Return -1 here, and the caller closes connection.
                        return -1;
                    }

                    break;
                }
                case 'W': {  // FS_WRITEBLOCK <username> <pathname> <block><NULL><data>
                    iss >> arg3;
                    // copy anything in msg that is after null to data_buf
                    memcpy(data_buf, msg + strlen(msg) + 1, recvd - strlen(msg) - 1);
                    ssize_t temp_received = recvd - strlen(msg) - 1;
                    if (temp_received != FS_BLOCKSIZE) {
                        // now let us try to recv more if we didnt get all data
                        rval = recv(connectionfd, msg + recvd, FS_BLOCKSIZE - temp_received, MSG_WAITALL);
                        // right now we have written so next time copy
                        recvd += rval;
                        // after recieved everything copy in to the
                        memcpy(data_buf + temp_received, msg + strlen(msg) + 1 + temp_received,
                               recvd - strlen(msg) - 1 - temp_received);
                    }

                    new_op.op = FS_WRITEBLOCK;
                    new_op.username = arg1;
                    new_op.pathname = arg2;
                    new_op.block = (int16_t)stoi(arg3);
                    new_op.data = data_buf;

                    if (new_op.block >= (int16_t)FS_MAXFILEBLOCKS || new_op.block < 0) {
                        perror("Invalid Block");
                        return -1;
                    }

                    std::string s = "FS_WRITEBLOCK " + arg1 + " " + arg2 + " " + arg3;
                    // TODO make sure this works, but based on memcpy logic above it should work.
                    if (strcmp(s.c_str(), msg) != 0) {
                        // Return -1 here, and the caller closes connection.
                        return -1;
                    }

                    break;
                }
                case 'C': {  // FS_CREATE <username> <pathname> <type><NULL>
                    iss >> arg3;

                    new_op.op = FS_CREATE;
                    new_op.username = arg1;
                    new_op.pathname = arg2;
                    new_op.type = arg3[0];

                    if (new_op.type != 'd' && new_op.type != 'f') {
                        perror("Invalid Type");
                        return -1;
                    }

                    // invalid request with extra whitespace!
                    std::string s = "FS_CREATE " + arg1 + " " + arg2 + " " + arg3;
                    if (strcmp(s.c_str(), msg) != 0) {
                        // Return -1 here, and the caller closes connection.
                        return -1;
                    }

                    break;
                }
                case 'D': {  // FS_DELETE <username> <pathname><NULL>
                    new_op.op = FS_DELETE;
                    new_op.username = arg1;
                    new_op.pathname = arg2;

                    std::string s = "FS_DELETE " + arg1 + " " + arg2;
                    if (strcmp(s.c_str(), msg) != 0) {
                        // Return -1 here, and the caller closes connection.
                        return -1;
                    }
                    break;
                }

                default:
                    perror("Invalid Command");
                    return -1;
            }
            break;
        }
    } while (rval > 0);  // recv() returns 0 when client closes

    if (new_op.username.length() > FS_MAXUSERNAME || new_op.pathname.length() > FS_MAXPATHNAME) {
        perror("Path or username too long");
        return -1;
    }

    assert(new_op.op != FS_NOOP);
    return 0;
}

int end_transaction(int connectionfd, fs_operation_t& new_op) {
    std::string reply;

    switch (new_op.op) {
        case FS_READBLOCK:  // FS_READBLOCK <username> <pathname> <block><NULL>
            reply.append("FS_READBLOCK ");
            reply.append(new_op.username);
            reply.append(" ");
            reply.append(new_op.pathname);
            reply.append(" ");
            reply.append(std::to_string(new_op.block));
            break;

        case FS_WRITEBLOCK:  // FS_WRITEBLOCK <username> <pathname> <block><NULL><data>
            reply.append("FS_WRITEBLOCK ");
            reply.append(new_op.username);
            reply.append(" ");
            reply.append(new_op.pathname);
            reply.append(" ");
            reply.append(std::to_string(new_op.block));
            // TODO: Does data go after?
            // No
            break;

        case FS_CREATE:  // FS_CREATE <username> <pathname> <type><NULL>
            reply.append("FS_CREATE ");
            reply.append(new_op.username);
            reply.append(" ");
            reply.append(new_op.pathname);
            reply.append(" ");
            reply.push_back(new_op.type);  // bug here, treats as int! needed push_back()
            break;

        case FS_DELETE:  // FS_DELETE <username> <pathname><NULL>
            reply.append("FS_DELETE ");
            reply.append(new_op.username);
            reply.append(" ");
            reply.append(new_op.pathname);
            break;

        default:
            perror("Invalid Operation in End Transaction");
            free(new_op.data);
            return -1;
    }

    if (new_op.op == FS_READBLOCK) {
        char data[reply.length() + 1 + FS_BLOCKSIZE];
        strcpy(data, reply.c_str());
        memcpy(data + reply.length() + 1, new_op.data, FS_BLOCKSIZE);

        if (send_message(connectionfd, (const char*)data, reply.length() + 1 + FS_BLOCKSIZE) ==
            -1) {  // Send Reply to Client
            perror("Response with Data cannot be sent");
            new_op.op = FS_NOOP;
            free(new_op.data);
            return -1;
        }
    } else {
        if (send_message(connectionfd, reply.c_str(), strlen(reply.c_str()) + 1) == -1) {  // Send Reply to Client
            perror("Response cannot be sent");
            new_op.op = FS_NOOP;
            free(new_op.data);
            return -1;
        }
    }

    // (2) Close connection
    close(connectionfd);

    return 0;
}
// initialize filesystem. no need for locks here because it's OS doing all of this!
void initialize_filesystem() {
    // page 0 is root, always occupied!

    for (uint32_t i = 0; i < FS_DISKSIZE; ++i) {
        empty_disk_blocks.insert(i);

        // initialize locks here! makes job easier after deletion etc
        lock_map[i] = std::make_unique<boost::shared_mutex>();
    }

    // fix here. can't use ptr, must be current_inode
    fs_inode current_inode;
    uint32_t current_inode_diskblock;
    fs_direntry dir_entries[NUM_DIRENTRY_PER_DISK_BLOCK];

    std::queue<uint32_t> inodes_to_process;
    inodes_to_process.push(0);

    while (!inodes_to_process.empty()) {
        current_inode_diskblock = inodes_to_process.front();
        inodes_to_process.pop();
        empty_disk_blocks.erase(current_inode_diskblock);
        diskblock_exists[current_inode_diskblock] = true;

        // read the current inode from its diskblock
        disk_readblock(current_inode_diskblock, &current_inode);

        // directory type
        if (current_inode.type == 'd') {
            for (size_t i = 0; i < current_inode.size; ++i) {
                // for every disk block in this directory inode, read it to array of dir_entries[8]
                disk_readblock(current_inode.blocks[i], (void*)dir_entries);

                // then check if any of those 8 dir_entries is actually used
                for (size_t j = 0; j < NUM_DIRENTRY_PER_DISK_BLOCK; ++j) {
                    // if valid (used) add that block to be processed and remove from set
                    if (dir_entries[j].inode_block != 0) {
                        inodes_to_process.push(dir_entries[j].inode_block);
                    }
                }
                assert(empty_disk_blocks.erase(current_inode.blocks[i]) == 1);
                diskblock_exists[current_inode.blocks[i]] = true;
            }
        }
        // file type, simply mark all the disk_blocks as "used" (i.e., delete from empty_disk_blocks)
        else if (current_inode.type == 'f') {
            for (size_t i = 0; i < current_inode.size; ++i) {
                assert(empty_disk_blocks.erase(current_inode.blocks[i]) == 1);
                diskblock_exists[current_inode.blocks[i]] = true;
            }
        } else {
            assert(false);  // should never reach here!
        }
    }
}

int main(int argc, char** argv) {
    // initialize potentially non-empty filesystem per spec 5.2
    initialize_filesystem();

    // Port Assignment
    static int sockfd = -1;
    static int port = 0;
    static sockaddr_in_t addr;

    if (argc == 1) {  // Get Port
        assert(port == 0);
    } else {
        if (argc == 2) {  // Assign Port from Arg
            port = atoi(argv[1]);
            assert(port >= 1024 && port <= 65535);
        } else {
            perror("Wrong Arguments");
            return -1;
        }
    }

    // Start Listening
    start_server(sockfd, port, addr);
    // Print port as per 5.2
    print_port(port);
    assert(sockfd != -1);

    // Handling and thread creation
    while (true) {
        int connectionfd = accept(sockfd, NULL, NULL);

        if (connectionfd == -1) {
            perror("Error accepting connection");
            return -1;
        }

        boost::thread t(handle_connection, connectionfd);
        t.detach();  // said to do so at spec
    }

    return 0;
}

int handle_connection(int connectionfd) {  // Per Thread Operation
    fs_operation_t current_op;

    if (parse_msg(connectionfd, current_op) == -1) {
        free(current_op.data);
        close(connectionfd);
        return -1;
    }

    // Now do File System Work, Need to free(current_op.data) after work
    // read the root node

    fs_inode temp;
    std::string temp_path = current_op.pathname;
    std::vector<std::string> vec_names;

    // first char must be '/' for strtok to work!
    if (temp_path[0] != '/') {
        close(connectionfd);
        return -1;
    }

    // last char can't be '/' as per spec! our code incorrectly worked with this!
    if (temp_path[temp_path.size() - 1] == '/') {
        close(connectionfd);
        return -1;
    }

    std::istringstream path_stream(temp_path);
    std::string segment;
    while (std::getline(path_stream, segment, '/')) {
        if (!segment.empty()) {
            if (segment.size() > (size_t)FS_MAXFILENAME) {
                close(connectionfd);
                return -1;
            }
            vec_names.push_back(segment);
        }
    }

    if (vec_names.empty()) {
        close(connectionfd);
        return -1;
    }

    internal_mutex.lock_shared();
    boost::shared_lock<boost::shared_mutex> current_inode_lock(*lock_map[0]);
    internal_mutex.unlock_shared();

    fs_inode current_inode;
    disk_readblock(0, static_cast<void*>(&current_inode));

    fs_direntry dir_entries[NUM_DIRENTRY_PER_DISK_BLOCK];
    uint32_t current_inode_index = 0;
    uint32_t next_inode;

    for (size_t i = 0; i < vec_names.size() - 1; ++i) {
        std::string& temp_dir = vec_names[i];

        bool file_found = false;
        for (size_t j = 0; j < current_inode.size; j++) {
            disk_readblock(current_inode.blocks[j], dir_entries);
            for (size_t k = 0; k < NUM_DIRENTRY_PER_DISK_BLOCK; ++k) {
                if (dir_entries[k].inode_block != 0 && strcmp(dir_entries[k].name, temp_dir.c_str()) == 0) {
                    next_inode = dir_entries[k].inode_block;
                    file_found = true;
                    break;
                }
            }
            if (file_found) {
                break;
            }
        }

        if (!file_found) {
            close(connectionfd);
            return -1;
        }

        internal_mutex.lock_shared();
        boost::shared_lock<boost::shared_mutex> next_inode_lock(*lock_map[next_inode]);
        internal_mutex.unlock_shared();
        disk_readblock(next_inode, static_cast<void*>(&temp));

        if (strcmp(temp.owner, current_op.username.c_str()) != 0) {
            close(connectionfd);
            return -1;
        }

        current_inode = temp;
        current_inode_index = next_inode;
        next_inode_lock.swap(current_inode_lock);
    }

    // name of the file to be created!
    std::string& last_filename = vec_names.back();
    char data[FS_BLOCKSIZE];

    if (current_op.op == FS_READBLOCK) {
        bool file_found = false;

        for (size_t j = 0; j < current_inode.size; j++) {
            disk_readblock(current_inode.blocks[j], (void*)&dir_entries);
            for (size_t k = 0; k < NUM_DIRENTRY_PER_DISK_BLOCK; ++k) {
                if (dir_entries[k].inode_block != 0 && strcmp(dir_entries[k].name, last_filename.c_str()) == 0) {
                    next_inode = dir_entries[k].inode_block;
                    file_found = true;
                    break;
                }
            }
            if (file_found) {
                break;
            }
        }

        if (!file_found) {
            close(connectionfd);
            return -1;
        }

        // Read the file of interest in current_inode
        internal_mutex.lock_shared();
        boost::shared_lock<boost::shared_mutex> next_inode_lock(*lock_map[next_inode]);
        if (!diskblock_exists[next_inode]) {
            close(connectionfd);
            internal_mutex.unlock_shared();
            return -1;
        }
        internal_mutex.unlock_shared();
        disk_readblock(next_inode, &temp);

        if (vec_names.size() == 1) {
            if (strcmp(temp.owner, current_op.username.c_str()) != 0) {
                close(connectionfd);
                return -1;
            }
        }

        current_inode = temp;

        if (current_inode.type != 'f') {
            close(connectionfd);
            return -1;
        }

        if (current_op.block >= (int16_t)current_inode.size) {
            close(connectionfd);
            return -1;
        }

        disk_readblock(current_inode.blocks[current_op.block], data);
        current_op.data = (void*)data;

    } else if (current_op.op == FS_WRITEBLOCK) {
        bool file_found = false;

        // here we are holding reader current_inode lock
        for (size_t i = 0; i < current_inode.size; i++) {
            disk_readblock(current_inode.blocks[i], &dir_entries);
            for (size_t j = 0; j < NUM_DIRENTRY_PER_DISK_BLOCK; ++j) {
                if (dir_entries[j].inode_block != 0 && strcmp(dir_entries[j].name, last_filename.c_str()) == 0) {
                    next_inode = dir_entries[j].inode_block;
                    file_found = true;
                    break;
                }
            }
            if (file_found) {
                break;
            }
        }

        if (!file_found) {
            close(connectionfd);
            return -1;
        }

        // Read the file of interest in current_inode
        // Let's include this for consistency
        internal_mutex.lock_shared();
        boost::unique_lock<boost::shared_mutex> next_inode_lock(*lock_map[next_inode]);
        if (!diskblock_exists[next_inode]) {
            close(connectionfd);
            internal_mutex.unlock_shared();
            return -1;  // return -1 gives up the next_inode_lock
        }
        internal_mutex.unlock_shared();
        disk_readblock(next_inode, static_cast<void*>(&temp));

        if (vec_names.size() == 1) {
            if (strcmp(temp.owner, current_op.username.c_str()) != 0) {
                close(connectionfd);
                return -1;
            }
        }

        current_inode = temp;

        if (current_inode.type != 'f') {
            close(connectionfd);
            return -1;
        }

        // cant write to more than size! (can write to exactly index size!)
        if (current_op.block > (int16_t)current_inode.size) {
            close(connectionfd);
            return -1;
        }

        // allocate a new block for file if we dont have the necessary one
        if (current_op.block == (int16_t)current_inode.size) {
            if (current_inode.size >= FS_MAXFILEBLOCKS) {
                close(connectionfd);
                return -1;
            }

            internal_mutex.lock();

            if (empty_disk_blocks.empty()) {
                internal_mutex.unlock();
                close(connectionfd);
                return -1;
            }
            uint32_t block_to_write_to = *empty_disk_blocks.begin();
            empty_disk_blocks.erase(empty_disk_blocks.begin());
            diskblock_exists[block_to_write_to] = true;
            internal_mutex.unlock();

            disk_writeblock(block_to_write_to, static_cast<void*>(current_op.data));
            current_inode.blocks[current_inode.size] = block_to_write_to;
            ++current_inode.size;
            disk_writeblock(next_inode, static_cast<void*>(&current_inode));
        } else {
            // write to an existing allocated block
            disk_writeblock(current_inode.blocks[current_op.block], static_cast<void*>(current_op.data));
        }

    } else if (current_op.op == FS_CREATE) {
        internal_mutex.lock_shared();
        if (empty_disk_blocks.empty()) {
            close(connectionfd);
            internal_mutex.unlock_shared();
            return -1;
        }

        {
            boost::shared_lock<boost::shared_mutex> next_dummy;
            current_inode_lock.swap(next_dummy);
        }

        boost::unique_lock<boost::shared_mutex> writer_lock(*lock_map[current_inode_index]);
        if (!diskblock_exists[current_inode_index]) {
            close(connectionfd);
            internal_mutex.unlock_shared();
            return -1;
        }
        internal_mutex.unlock_shared();

        bool empty_found = false;
        fs_direntry cached_direntry[8];
        uint32_t diskid_of_directory;
        uint32_t index_inside_direntry;

        // If the file already exists, can't be created. exit.
        for (size_t i = 0; i < current_inode.size; ++i) {
            disk_readblock(current_inode.blocks[i], dir_entries);
            for (size_t j = 0; j < NUM_DIRENTRY_PER_DISK_BLOCK; ++j) {
                if (!empty_found && dir_entries[j].inode_block == 0) {
                    empty_found = true;
                    for (size_t k = 0; k < NUM_DIRENTRY_PER_DISK_BLOCK; ++k) {
                        cached_direntry[k] = dir_entries[k];
                    };
                    diskid_of_directory = current_inode.blocks[i];
                    index_inside_direntry = j;
                }

                // CHECK FOR DUPLICATE
                if (strcmp(dir_entries[j].name, last_filename.c_str()) == 0) {
                    close(connectionfd);
                    return -1;
                }
            }
        }

        if (!empty_found) {
            if (current_inode.size >= FS_MAXFILEBLOCKS) {
                close(connectionfd);
                return -1;
            }
        }

        internal_mutex.lock();
        uint32_t block_to_write_to = *empty_disk_blocks.begin();
        empty_disk_blocks.erase(empty_disk_blocks.begin());
        diskblock_exists[block_to_write_to] = true;
        internal_mutex.unlock();

        fs_inode fsi;
        strcpy(fsi.owner, current_op.username.c_str());

        fsi.size = 0;

        if (current_op.type == 'd') {
            fsi.type = 'd';
        } else if (current_op.type == 'f') {
            fsi.type = 'f';
        }

        internal_mutex.lock_shared();
        boost::unique_lock<boost::shared_mutex> new_inode_lock(*lock_map[block_to_write_to]);
        internal_mutex.unlock_shared();
        disk_writeblock(block_to_write_to, &fsi);

        if (!empty_found) {
            internal_mutex.lock();
            if (!(empty_disk_blocks.size() >= 1)) {
                close(connectionfd);
                internal_mutex.unlock();
                return -1;
            }

            uint32_t diskblock_for_new_direntries = *empty_disk_blocks.begin();
            empty_disk_blocks.erase(empty_disk_blocks.begin());
            diskblock_exists[diskblock_for_new_direntries] = true;
            internal_mutex.unlock();

            internal_mutex.lock_shared();
            boost::unique_lock<boost::shared_mutex> new_inode_lock(*lock_map[diskblock_for_new_direntries]);
            internal_mutex.unlock_shared();

            fs_direntry new_direntry_block[NUM_DIRENTRY_PER_DISK_BLOCK];
            for (size_t j = 0; j < NUM_DIRENTRY_PER_DISK_BLOCK; ++j) {
                new_direntry_block[j].inode_block = 0;
            }

            // update new direntry's "pointing to block"
            new_direntry_block[0].inode_block = block_to_write_to;
            // update the new direntry's "pointing to filename"
            strcpy(new_direntry_block[0].name, last_filename.c_str());
            // write the new direntry block of 8 direntries to disk
            disk_writeblock(diskblock_for_new_direntries, new_direntry_block);

            // update the current inode
            current_inode.blocks[current_inode.size] = diskblock_for_new_direntries;
            ++current_inode.size;

            disk_writeblock(current_inode_index, &current_inode);
        } else {
            strcpy(cached_direntry[index_inside_direntry].name, last_filename.c_str());
            cached_direntry[index_inside_direntry].inode_block = block_to_write_to;
            disk_writeblock(diskid_of_directory, cached_direntry);
        }

    } else if (current_op.op == FS_DELETE) {
        internal_mutex.lock_shared();
        {
            boost::shared_lock<boost::shared_mutex> next_dummy;
            current_inode_lock.swap(next_dummy);
        }
        boost::unique_lock<boost::shared_mutex> writer_lock(*lock_map[current_inode_index]);
        if (!diskblock_exists[current_inode_index]) {
            close(connectionfd);
            internal_mutex.unlock_shared();
            return -1;
        }

        internal_mutex.unlock_shared();

        bool found = false;
        fs_inode file_to_delete;
        uint32_t updated_direntry_block_index;

        for (size_t i = 0; i < current_inode.size && !found; ++i) {
            disk_readblock(current_inode.blocks[i], dir_entries);
            for (size_t j = 0; j < NUM_DIRENTRY_PER_DISK_BLOCK; ++j) {
                // found the file that needs to be deleteed!
                if (strcmp(dir_entries[j].name, last_filename.c_str()) == 0) {
                    // found, do some work
                    updated_direntry_block_index = i;
                    found = true;
                    uint32_t diskblock_of_inode_to_delete = dir_entries[j].inode_block;

                    internal_mutex.lock_shared();
                    boost::unique_lock<boost::shared_mutex> file_to_delete_lock(
                        *lock_map[diskblock_of_inode_to_delete]);
                    if (!diskblock_exists[diskblock_of_inode_to_delete]) {
                        close(connectionfd);
                        internal_mutex.unlock_shared();
                        return -1;
                    }

                    internal_mutex.unlock_shared();
                    disk_readblock(diskblock_of_inode_to_delete, &file_to_delete);

                    if (strcmp(file_to_delete.owner, current_op.username.c_str()) != 0) {
                        close(connectionfd);
                        return -1;
                    }

                    // if it is directory type, and there are any blocks associated with directory
                    if (file_to_delete.type == 'd' && file_to_delete.size != 0) {
                        close(connectionfd);
                        return -1;
                    }

                    if (file_to_delete.type == 'f') {
                        // notice that this does not cause it to be O(N^3) because it runs only once! It's O(N^2)
                        internal_mutex.lock();
                        for (size_t k = 0; k < file_to_delete.size; ++k) {
                            // add all the blocks to empty!
                            empty_disk_blocks.insert(file_to_delete.blocks[k]);
                            diskblock_exists[file_to_delete.blocks[k]] = false;
                        }
                        internal_mutex.unlock();
                    }

                    dir_entries[j].inode_block = 0;
                    strcpy(dir_entries[j].name, "\n");  // to indicate no one owns it incase there are errors later

                    // now available block! do it at the end when deletion is confirmed!
                    internal_mutex.lock();
                    empty_disk_blocks.insert(diskblock_of_inode_to_delete);
                    diskblock_exists[diskblock_of_inode_to_delete] = false;
                    internal_mutex.unlock();

                    break;
                }
            }
            if (found) {
                break;
            }
        }

        if (!found) {
            close(connectionfd);
            return -1;
        }

        bool all_empty = true;
        for (size_t i = 0; i < NUM_DIRENTRY_PER_DISK_BLOCK; ++i) {
            if (dir_entries[i].inode_block != 0) {
                all_empty = false;
                break;
            }
        }

        if (all_empty) {
            internal_mutex.lock();
            empty_disk_blocks.insert(current_inode.blocks[updated_direntry_block_index]);
            diskblock_exists[current_inode.blocks[updated_direntry_block_index]] = false;
            internal_mutex.unlock();

            for (size_t i = updated_direntry_block_index; i < (current_inode.size - 1); ++i) {
                current_inode.blocks[i] = current_inode.blocks[i + 1];
            }
            --current_inode.size;
            disk_writeblock(current_inode_index, &current_inode);

        }  // write back the dir_entries array
        else {
            disk_writeblock(current_inode.blocks[updated_direntry_block_index], &dir_entries);
        }
    }

    if (end_transaction(connectionfd, current_op) == -1) {
        perror("Transaction cannot be ended");
        free(current_op.data);
        return -1;
    }

    return 0;
}

void print(const std::string& log_msg, bool endline = true) {
    boost::lock_guard guard(cout_lock);
    std::cout << log_msg;
    if (endline == false) {
        std::cout << "\n";
    }
}