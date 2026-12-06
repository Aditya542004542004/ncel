// Assignment 13: UDP File Transfer - CLIENT (receiver)
// Run: ./client 127.0.0.1 received.mp3
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    const char* ip   = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* name = (argc > 2) ? argv[2] : "received.bin";

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9090);
    inet_pton(AF_INET, ip, &server.sin_addr);

    sendto(sock, "GET", 3, 0, (sockaddr*)&server, sizeof(server));   // ask for file

    ofstream file(name, ios::binary);
    char buf[1024];
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf), 0, nullptr, nullptr);
        if (n <= 0) break;                               // empty datagram = end of file
        file.write(buf, n);
    }
    cout << "File saved as " << name << endl;
    close(sock);
    return 0;
}
