// Assignment 11b: TCP Remote Trigonometric Calculator - SERVER
// Client sends: "<function> <angle in degrees>"  e.g. "sin 30"
#include <iostream>
#include <sstream>
#include <cmath>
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
    cout << "Trig server ready...\n";
    int client = accept(server, nullptr, nullptr);

    char buf[256];
    while (true) {
        memset(buf, 0, sizeof(buf));
        int n = recv(client, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;

        string fn; double deg;
        stringstream ss(buf);
        ss >> fn >> deg;
        double rad = deg * M_PI / 180.0;                 // C++ trig works in radians

        string result;
        if      (fn == "sin") result = to_string(sin(rad));
        else if (fn == "cos") result = to_string(cos(rad));
        else if (fn == "tan") result = to_string(tan(rad));
        else if (fn == "cot") result = to_string(1.0 / tan(rad));
        else if (fn == "sec") result = to_string(1.0 / cos(rad));
        else if (fn == "cosec") result = to_string(1.0 / sin(rad));
        else result = "Error: unknown function";

        cout << "Request: " << buf << " -> " << result << endl;
        send(client, result.c_str(), result.size(), 0);
    }
    close(client);
    close(server);
    return 0;
}
