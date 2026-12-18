#include <iostream>
#include <string>
using namespace std;

int gcdValue(int x, int y) {
    while (y != 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    return x;
}

int main() {
    string cipher;

    cout << "Enter cipher text (A-Z): ";
    getline(cin, cipher);
    while (cipher.size() == 0) {
        getline(cin, cipher);
    }

    for (int i = 0; i < (int)cipher.size(); i++) {
        if (cipher[i] >= 'a' && cipher[i] <= 'z') {
            cipher[i] = cipher[i] - 'a' + 'A';
        }
    }

    cout << endl;
    int count = 0;

    for (int a = 0; a < 26; a++) {
        if (gcdValue(a, 26) != 1) {
            continue;
        }

        int aInverse = -1;
        for (int i = 1; i < 26; i++) {
            if ((a * i) % 26 == 1) {
                aInverse = i;
                break;
            }
        }

        for (int b = 0; b < 26; b++) {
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

            count++;
            cout << "a = " << a << ", b = " << b << " : " << plain << endl;
        }
    }

    cout << "Total candidates tested: " << count << endl;
    return 0;
}
