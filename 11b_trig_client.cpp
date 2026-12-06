// Assignment 11b: TCP Remote Trigonometric Calculator - CLIENT
// Type:  sin 30   /  cos 60  /  tan 45   (q to quit)
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip = (argc > 1) ? argv[1] : "127.0.0.1";
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, ip, &server.sin_addr);
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) { cout << "Connect failed\n"; return 1; }

    string line;
    while (true) {
        cout << "Enter (function angle) or q: ";
        getline(cin, line);
        if (line == "q" || line.empty()) break;
        send(sock, line.c_str(), line.size(), 0);        // send expression

        char buf[256];
        memset(buf, 0, sizeof(buf));
        recv(sock, buf, sizeof(buf) - 1, 0);             // get answer
        cout << "Result: " << buf << endl;
    }
    close(sock);
    return 0;
}
