// Assignment 19: Multithreaded UDP Chat (peer-to-peer, same program on both machines)
// One thread RECEIVES while main thread SENDS, so both happen at the same time.
// Compile: g++ 19_udp_chat.cpp -o udpchat -pthread
// Run on A: ./udpchat 5000 127.0.0.1 6000     (my port, peer IP, peer port)
// Run on B: ./udpchat 6000 127.0.0.1 5000
#include <iostream>
#include <thread>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

// Thread: wait for datagrams and print them
void receiver(int sock) {
    char buf[1024];
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, nullptr, nullptr);
        if (n > 0) { buf[n] = '\0'; cout << "\nPeer: " << buf << endl; }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 4) { cout << "Usage: ./udpchat <myPort> <peerIP> <peerPort>\n"; return 1; }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in me{};                                    // my address (to receive)
    me.sin_family = AF_INET;
    me.sin_addr.s_addr = INADDR_ANY;
    me.sin_port = htons(atoi(argv[1]));
    bind(sock, (sockaddr*)&me, sizeof(me));

    sockaddr_in peer{};                                  // peer address (to send)
    peer.sin_family = AF_INET;
    peer.sin_port = htons(atoi(argv[3]));
    inet_pton(AF_INET, argv[2], &peer.sin_addr);

    thread(receiver, sock).detach();                     // start receiver thread

    string line;
    while (getline(cin, line))                           // main thread: send
        sendto(sock, line.c_str(), line.size(), 0, (sockaddr*)&peer, sizeof(peer));
    return 0;
}
