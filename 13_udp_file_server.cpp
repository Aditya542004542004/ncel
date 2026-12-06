// Assignment 13: UDP File Transfer - SERVER (sender)
// UDP has no connection: we use bind() + recvfrom() + sendto().
// Protocol: client sends any datagram ("GET") -> server learns client address ->
//           server sends file in 1024-byte datagrams -> an EMPTY datagram means "end".
// Works for text, script, audio, video (binary mode). Run: ./server song.mp3
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) { cout << "Usage: ./server <filename>\n"; return 1; }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);           // SOCK_DGRAM = UDP
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9090);
    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "UDP server waiting for request...\n";

    char buf[1024];
    sockaddr_in client{};
    socklen_t len = sizeof(client);
    recvfrom(sock, buf, sizeof(buf), 0, (sockaddr*)&client, &len);   // get client address

    ifstream file(argv[1], ios::binary);
    if (!file) { cout << "Cannot open file\n"; return 1; }
    while (file.read(buf, sizeof(buf)) || file.gcount() > 0) {
        sendto(sock, buf, file.gcount(), 0, (sockaddr*)&client, len);
        usleep(1000);                                    // tiny pause so packets are not dropped
    }
    sendto(sock, buf, 0, 0, (sockaddr*)&client, len);    // empty datagram = END
    cout << "File sent.\n";
    close(sock);
    return 0;
}
