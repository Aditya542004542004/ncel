// Assignment 4: CRC using modulo-2 (XOR) polynomial division
// Example: data = 100100, generator = 1101 (x^3 + x^2 + 1)
#include <iostream>
#include <string>
using namespace std;

// Modulo-2 division: returns remainder (length = generator.size()-1)
string divide(string data, string gen) {
    int n = gen.size();
    for (int i = 0; i <= (int)data.size() - n; i++) {
        if (data[i] == '1')                       // only divide when leading bit is 1
            for (int j = 0; j < n; j++)           // XOR generator into data
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
    }
    return data.substr(data.size() - (n - 1));    // last n-1 bits = remainder
}

int main() {
    string data, gen;
    cout << "Enter data bits: ";      cin >> data;
    cout << "Enter generator bits: "; cin >> gen;

    // SENDER: append (n-1) zeros, divide, remainder is the CRC
    string padded = data + string(gen.size() - 1, '0');
    string crc = divide(padded, gen);
    string sent = data + crc;                     // transmitted frame
    cout << "CRC bits         : " << crc << endl;
    cout << "Transmitted frame: " << sent << endl;

    // CHANNEL: optionally corrupt a bit
    string recv = sent;
    int pos;
    cout << "Flip which bit (1-" << recv.size() << ")? 0 = none: ";
    cin >> pos;
    if (pos > 0 && pos <= (int)recv.size()) recv[pos - 1] = (recv[pos - 1] == '0') ? '1' : '0';
    cout << "Received frame   : " << recv << endl;

    // RECEIVER: divide whole frame; remainder all zeros => no error
    string rem = divide(recv, gen);
    if (rem.find('1') == string::npos) cout << "No error detected.\n";
    else cout << "Error detected! (remainder " << rem << ")\n";
    return 0;
}
