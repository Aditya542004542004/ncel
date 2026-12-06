// Assignment 16: DNS Lookup (forward and reverse)
// Forward: hostname -> IP using getaddrinfo()
// Reverse: IP -> hostname using getnameinfo()
#include <iostream>
#include <string>
#include <cstring>
#include <netdb.h>
#include <arpa/inet.h>
using namespace std;

// Forward lookup: URL -> IP addresses
void forward(const string& host) {
    addrinfo hints{}, *res;
    hints.ai_family = AF_UNSPEC;                         // IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0) {
        cout << "Lookup failed\n";
        return;
    }
    for (addrinfo* p = res; p != nullptr; p = p->ai_next) {   // list of results
        char ip[INET6_ADDRSTRLEN];
        void* a = (p->ai_family == AF_INET)
                  ? (void*)&((sockaddr_in*)p->ai_addr)->sin_addr
                  : (void*)&((sockaddr_in6*)p->ai_addr)->sin6_addr;
        inet_ntop(p->ai_family, a, ip, sizeof(ip));            // binary -> text
        cout << (p->ai_family == AF_INET ? "IPv4: " : "IPv6: ") << ip << endl;
    }
    freeaddrinfo(res);
}

// Reverse lookup: IP -> hostname
void reverse(const string& ip) {
    sockaddr_in sa{};
    sa.sin_family = AF_INET;
    inet_pton(AF_INET, ip.c_str(), &sa.sin_addr);

    char host[NI_MAXHOST];
    if (getnameinfo((sockaddr*)&sa, sizeof(sa), host, sizeof(host), nullptr, 0, 0) == 0)
        cout << "Hostname: " << host << endl;
    else cout << "Reverse lookup failed\n";
}

int main() {
    int choice;
    string input;
    cout << "1. URL -> IP\n2. IP -> URL\nChoice: ";
    cin >> choice;
    cout << "Enter value: ";
    cin >> input;
    if (choice == 1) forward(input);
    else             reverse(input);
    return 0;
}
