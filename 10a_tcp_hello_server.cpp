// Assignment 10a: TCP Server - two-way message exchange
// Steps: socket() -> bind() -> listen() -> accept() -> recv()/send() -> close()
// Run server first:  ./server   (port 8080)
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);       // 1. create TCP socket

    sockaddr_in addr{};                                  // 2. set address
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;                   // accept from any IP
    addr.sin_port = htons(8080);                         // port (host->network order)
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    bind(server, (sockaddr*)&addr, sizeof(addr));        // 3. attach socket to port
    listen(server, 5);                                   // 4. start listening
    cout << "Server waiting on port 8080...\n";

    int client = accept(server, nullptr, nullptr);       // 5. wait for client
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    recv(client, buf, sizeof(buf) - 1, 0);               // 6. receive
    cout << "Client says: " << buf << endl;

    const char* reply = "Hello from Server";
    send(client, reply, strlen(reply), 0);               // 7. reply

    close(client);
    close(server);
    return 0;
}
