// Assignment 18: Multithreaded TCP Chat - SERVER
// One thread per client. Whatever a client sends is forwarded to all other clients.
// Compile: g++ 18_tcp_chat_server.cpp -o chat_server -pthread
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <algorithm>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

vector<int> clients;        // sockets of all connected clients
mutex lockClients;          // protects the vector (threads share it)

// Runs in its own thread for each client
void handleClient(int sock) {
    char buf[1024];
    while (true) {
        int n = recv(sock, buf, sizeof(buf), 0);
        if (n <= 0) break;                               // client left

        lock_guard<mutex> guard(lockClients);            // lock while using the list
        for (int other : clients)
            if (other != sock) send(other, buf, n, 0);   // forward to everyone else
    }
    {
        lock_guard<mutex> guard(lockClients);
        clients.erase(remove(clients.begin(), clients.end(), sock), clients.end());
    }
    close(sock);
    cout << "A client disconnected\n";
}

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 10);
    cout << "Chat server running on port 8080\n";

    while (true) {
        int client = accept(server, nullptr, nullptr);   // wait for new client
        {
            lock_guard<mutex> guard(lockClients);
            clients.push_back(client);
        }
        cout << "New client connected\n";
        thread(handleClient, client).detach();           // start its own thread
    }
}
