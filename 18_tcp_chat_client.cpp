// Assignment 18: Multithreaded TCP Chat - CLIENT
// Main thread SENDS what you type, a second thread RECEIVES messages at the same time.
// Compile: g++ 18_tcp_chat_client.cpp -o chat_client -pthread
// Run: ./chat_client 127.0.0.1 Alice
#include <iostream>
#include <thread>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

// Thread: keep printing whatever the server forwards
void receiver(int sock) {
    char buf[1024];
    int n;
    while ((n = recv(sock, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[n] = '\0';
        cout << "\n" << buf << endl;
    }
    cout << "Disconnected from server\n";
    exit(0);
}

int main(int argc, char* argv[]) {
    const char* ip = (argc > 1) ? argv[1] : "127.0.0.1";
    string name    = (argc > 2) ? argv[2] : "User";

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, ip, &server.sin_addr);
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) { cout << "Connect failed\n"; return 1; }

    thread(receiver, sock).detach();                     // start receiving thread

    string line;
    while (getline(cin, line)) {                         // main thread: sending
        string msg = name + ": " + line;
        send(sock, msg.c_str(), msg.size(), 0);
    }
    close(sock);
    return 0;
}
