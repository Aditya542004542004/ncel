// Assignment 12: TCP Media Transfer (audio / video) - CLIENT
// SAME code as file transfer: files are just bytes, saved in BINARY mode (.mp3 .wav .mp4 ...).
// Run: ./client 127.0.0.1 received.mp4
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip   = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* name = (argc > 2) ? argv[2] : "received.txt";

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, ip, &server.sin_addr);
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) { cout << "Connect failed\n"; return 1; }

    ofstream file(name, ios::binary);                    // file to save into
    char buf[1024];
    int n;
    while ((n = recv(sock, buf, sizeof(buf), 0)) > 0)    // recv returns 0 when server closes
        file.write(buf, n);                              // write exactly n bytes

    cout << "File saved as " << name << endl;
    close(sock);
    return 0;
}
