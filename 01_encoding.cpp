// Assignment 1: Digital Encoding Schemes
// Input: a bit string like 1011001. Output: signal levels (+ = high, - = low, 0 = zero)
// Run: g++ 01_encoding.cpp -o enc && ./enc
#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter bits (e.g. 1011001): ";
    cin >> bits;

    // 1a. Unipolar NRZ: 1 -> +, 0 -> 0 (only positive voltage used)
    cout << "\nUnipolar NRZ   : ";
    for (char b : bits) cout << (b == '1' ? "+ " : "0 ");

    // 1a. Polar NRZ-L: 1 -> +, 0 -> - (both polarities used)
    cout << "\nPolar / NRZ-L  : ";
    for (char b : bits) cout << (b == '1' ? "+ " : "- ");

    // 1b. NRZ-I: bit 1 -> INVERT the level, bit 0 -> keep the level
    cout << "\nNRZ-I          : ";
    char level = '-';                       // starting level
    for (char b : bits) {
        if (b == '1') level = (level == '+') ? '-' : '+';   // flip on 1
        cout << level << " ";
    }

    // 1b. Bipolar AMI: 0 -> zero, 1 -> alternate +, -, +, -
    cout << "\nBipolar AMI    : ";
    char lastOne = '-';                     // so the first '1' becomes +
    for (char b : bits) {
        if (b == '0') cout << "0 ";
        else {
            lastOne = (lastOne == '+') ? '-' : '+';         // alternate
            cout << lastOne << " ";
        }
    }

    // 1c. Manchester (IEEE): 1 -> low-to-high (-+), 0 -> high-to-low (+-)
    // Every bit has a transition in the MIDDLE.
    cout << "\nManchester     : ";
    for (char b : bits) cout << (b == '1' ? "-+ " : "+- ");

    // 1c. Differential Manchester:
    // Middle transition ALWAYS exists (used for clock).
    // Bit 0 -> extra transition at start of bit; Bit 1 -> no transition at start.
    cout << "\nDiff Manchester: ";
    char cur = '-';                         // level at the end of previous bit
    for (char b : bits) {
        if (b == '0') cur = (cur == '+') ? '-' : '+';   // 0: flip at start
        cout << cur;                                    // first half
        cur = (cur == '+') ? '-' : '+';                 // always flip in middle
        cout << cur << " ";                             // second half
    }
    cout << endl;
    return 0;
}
