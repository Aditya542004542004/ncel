// Assignment 3: Hamming Code error detection & correction (7-bit ASCII)
// 7 data bits need 4 parity bits -> 11-bit codeword.
// Parity bits sit at positions 1, 2, 4, 8 (powers of 2). Positions count from 1.
#include <iostream>
using namespace std;

const int N = 11;                         // total codeword length

bool isPowerOf2(int x) { return (x & (x - 1)) == 0; }

// Parity bit at position p covers every position whose binary form has the p bit set
void setParity(int code[]) {
    for (int p = 1; p <= N; p *= 2) {
        int sum = 0;
        for (int i = 1; i <= N; i++)
            if ((i & p) && i != p) sum += code[i];
        code[p] = sum % 2;                // even parity
    }
}

// Returns error position (0 = no error)
int findError(int code[]) {
    int pos = 0;
    for (int p = 1; p <= N; p *= 2) {
        int sum = 0;
        for (int i = 1; i <= N; i++)
            if (i & p) sum += code[i];    // include the parity bit itself
        if (sum % 2 != 0) pos += p;       // failed check adds its weight
    }
    return pos;
}

int main() {
    char ch;
    cout << "Enter one ASCII character: ";
    cin >> ch;

    // 1. Put 7 data bits into non-parity positions
    int code[N + 1] = {0};
    int bit = 6;                          // start from MSB of the 7-bit char
    for (int i = 1; i <= N; i++)
        if (!isPowerOf2(i)) code[i] = (ch >> bit--) & 1;

    // 2. Compute parity bits
    setParity(code);
    cout << "Hamming codeword: ";
    for (int i = 1; i <= N; i++) cout << code[i];

    // 3. Introduce an error (simulate noise)
    int errPos;
    cout << "\nEnter position (1-" << N << ") to flip, 0 for no error: ";
    cin >> errPos;
    if (errPos >= 1 && errPos <= N) code[errPos] ^= 1;
    cout << "Received codeword: ";
    for (int i = 1; i <= N; i++) cout << code[i];

    // 4. Detect and correct
    int found = findError(code);
    if (found == 0) cout << "\nNo error detected.\n";
    else {
        cout << "\nError at position " << found << ", correcting...\n";
        code[found] ^= 1;
    }

    // 5. Rebuild the character from data positions
    int value = 0;
    for (int i = 1; i <= N; i++)
        if (!isPowerOf2(i)) value = (value << 1) | code[i];
    cout << "Decoded character: " << (char)value << endl;
    return 0;
}
