// Assignment 7: Selective Repeat ARQ simulation
// Like Go-Back-N, but only the LOST frames are resent.
// Receiver buffers out-of-order frames.
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

bool lost() { return rand() % 100 < 25; }

int main() {
    srand(time(0));
    int total, N;
    cout << "Total frames: ";  cin >> total;
    cout << "Window size N: "; cin >> N;

    bool acked[100] = {false};                  // acked[i] = frame i delivered
    int base = 0;

    while (base < total) {
        int end = min(base + N, total);
        cout << "\nWindow: " << base << " to " << end - 1 << "\n";

        for (int i = base; i < end; i++) {
            if (acked[i]) continue;             // already done, skip
            cout << "Send frame " << i << "\n";
            if (lost()) cout << "  Frame " << i << " LOST (will resend only this)\n";
            else { acked[i] = true; cout << "  ACK " << i << " received\n"; }
        }

        while (base < total && acked[base]) base++;   // slide window past acked frames
    }
    cout << "\nAll frames sent successfully.\n";
    return 0;
}
