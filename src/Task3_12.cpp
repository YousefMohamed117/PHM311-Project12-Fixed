#include <iostream>
#include <string>
using namespace std;

int gcdValue(int x, int y) {
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    while (y != 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    return x;
}

int main() {
    int a, b;
    string message;

    cout << "Enter key a: ";
    cin >> a;
    cout << "Enter key b: ";
    cin >> b;
    cin.ignore();

    a = ((a % 26) + 26) % 26;
    b = ((b % 26) + 26) % 26;

    if (gcdValue(a, 26) != 1) {
        cout << "Error: a must be coprime with 26." << endl;
        return 1;
    }

    cout << "Enter message (A-Z): ";
    getline(cin, message);
    while (message.size() == 0) {
        getline(cin, message);
    }

    cout << endl;
    int aInverse = -1;
    for (int i = 1; i < 26; i++) {
        if ((a * i) % 26 == 1) {
            aInverse = i;
            break;
        }
    }

    string cipher = "";
    for (int i = 0; i < (int)message.size(); i++) {
        char c = message[i];
        if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
        if (c >= 'A' && c <= 'Z') {
            int x = c - 'A';
            int y = (a * x + b) % 26;
            cipher += char('A' + y);
        } else {
            cipher += c;
        }
    }

    cout << "Encryption formula: E(x) = (" << a << " * x + " << b << ") mod 26" << endl;
    cout << "Cipher text: " << cipher << endl;
    cout << "Deciphering keys: a^-1 = " << aInverse << ", b = " << b << endl;
    cout << "Decryption formula: D(y) = " << aInverse << " * (y - " << b << ") mod 26" << endl;

    string plain = "";
    for (int i = 0; i < (int)cipher.size(); i++) {
        char c = cipher[i];
        if (c >= 'A' && c <= 'Z') {
            int y = c - 'A';
            int x = (aInverse * (y - b)) % 26;
            if (x < 0) x += 26;
            plain += char('A' + x);
        } else {
            plain += c;
        }
    }

    cout << "Decrypted message: " << plain << endl;
    return 0;
}
