// Assignment 12: TCP Media Transfer (audio / video) - server
// SAME code as file transfer: files are just bytes, we open them in BINARY mode.
// Works for .mp3 .wav .mp4 etc. Usage is the same as assignment 10b.
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) { cout << "Usage: ./server <filename>\n"; return 1; }

    int server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);
    cout << "Waiting for client...\n";
    int client = accept(server, nullptr, nullptr);

    ifstream file(argv[1], ios::binary);                 // open file for reading
    if (!file) { cout << "Cannot open file\n"; return 1; }

    char buf[1024];
    while (file.read(buf, sizeof(buf)) || file.gcount() > 0)
        send(client, buf, file.gcount(), 0);             // send exactly what was read

    cout << "File sent.\n";
    close(client);                                       // closing tells client "done"
    close(server);
    return 0;
}
