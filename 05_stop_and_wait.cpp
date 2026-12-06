// Assignment 5: Stop-and-Wait / One-Bit ARQ simulation
// Sender sends ONE frame, waits for ACK. If frame/ACK lost -> timeout -> resend.
// Sequence number alternates 0,1,0,1 (that is the "one bit").
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

bool lost() { return rand() % 100 < 30; }      // 30% chance of loss

int main() {
    srand(time(0));
    int total;
    cout << "Number of frames to send: ";
    cin >> total;

    int seq = 0;                                // 1-bit sequence number
    for (int f = 1; f <= total; f++) {
        bool acked = false;
        while (!acked) {
            cout << "Sender: sending frame " << f << " (seq " << seq << ")\n";
            if (lost()) { cout << "   Frame LOST -> timeout, resend\n"; continue; }
            cout << "Receiver: got frame " << f << ", sending ACK " << (seq ^ 1) << "\n";
            if (lost()) { cout << "   ACK LOST -> timeout, resend\n"; continue; }
            cout << "Sender: ACK received\n";
            acked = true;
        }
        seq ^= 1;                               // flip 0<->1
    }
    cout << "All frames delivered.\n";
    return 0;
}
