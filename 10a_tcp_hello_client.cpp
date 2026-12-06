// Assignment 10a: TCP Client - two-way message exchange
// Steps: socket() -> connect() -> send()/recv() -> close()
// Run: ./client 127.0.0.1
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip = (argc > 1) ? argv[1] : "127.0.0.1"; // server IP

    int sock = socket(AF_INET, SOCK_STREAM, 0);          // 1. create socket

    sockaddr_in server{};                                // 2. server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, ip, &server.sin_addr);            // text IP -> binary

    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {  // 3. connect
        cout << "Connection failed\n";
        return 1;
    }

    const char* msg = "Hello from Client";
    send(sock, msg, strlen(msg), 0);                     // 4. send

    char buf[1024];
    memset(buf, 0, sizeof(buf));
    recv(sock, buf, sizeof(buf) - 1, 0);                 // 5. receive
    cout << "Server says: " << buf << endl;

    close(sock);
    return 0;
}
