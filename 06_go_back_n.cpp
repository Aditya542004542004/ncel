// Assignment 6: Go-Back-N ARQ simulation
// Sender sends up to N frames without waiting. If one is lost, the receiver
// discards everything after it, and the sender goes BACK and resends from the lost frame.
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

bool lost() { return rand() % 100 < 25; }      // 25% chance of loss

int main() {
    srand(time(0));
    int total, N;
    cout << "Total frames: ";  cin >> total;
    cout << "Window size N: "; cin >> N;

    int base = 0;                               // oldest unacknowledged frame
    while (base < total) {
        int end = min(base + N, total);         // window = [base, end)
        cout << "\nWindow: " << base << " to " << end - 1 << "\n";

        int i;
        for (i = base; i < end; i++) {
            cout << "Send frame " << i << "\n";
            if (lost()) {
                cout << "  Frame " << i << " LOST. Later frames discarded.\n";
                break;                          // stop here
            }
            cout << "  ACK " << i << " received\n";
        }
        if (i < end) cout << "  Timeout! Go back to frame " << i << "\n";
        base = i;                               // lost frame (or end) is the new base
    }
    cout << "\nAll frames sent successfully.\n";
    return 0;
}
