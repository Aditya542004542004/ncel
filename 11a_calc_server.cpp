// Assignment 11a: TCP Remote Arithmetic Calculator - SERVER
// Client sends:  "<num1> <op> <num2>"  e.g. "10 + 5"
// Server calculates and sends back the result as text.
#include <iostream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);
    cout << "Calculator server ready...\n";
    int client = accept(server, nullptr, nullptr);

    char buf[256];
    while (true) {
        memset(buf, 0, sizeof(buf));
        int n = recv(client, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;                               // client closed

        double a, b; char op;
        stringstream ss(buf);                            // split text into a, op, b
        ss >> a >> op >> b;

        string result;
        if      (op == '+') result = to_string(a + b);
        else if (op == '-') result = to_string(a - b);
        else if (op == '*') result = to_string(a * b);
        else if (op == '/') result = (b == 0) ? "Error: divide by zero" : to_string(a / b);
        else                result = "Error: bad operator";

        cout << "Request: " << buf << " -> " << result << endl;
        send(client, result.c_str(), result.size(), 0);
    }
    close(client);
    close(server);
    return 0;
}
