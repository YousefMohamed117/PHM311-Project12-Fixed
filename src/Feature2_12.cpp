#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Imp {
    int bits;
    int dash;
    int cover;
};

int n;
vector<int> minterms;
bool isMinterm[16];

string termText(Imp im) {
    string r = "";
    for (int i = 0; i < n; i++) {
        int bit = n - 1 - i;
        if (im.dash & (1 << bit)) continue;
        r += char('A' + i);
        if (((im.bits >> bit) & 1) == 0) r += "'";
    }
    if (r == "") r = "1";
    return r;
}

int literalCount(Imp im) {
    int c = 0;
    for (int i = 0; i < n; i++) {
        if (!(im.dash & (1 << i))) c++;
    }
    return c;
}

string binaryText(int x, int width) {
    string r = "";
    for (int i = width - 1; i >= 0; i--) {
        r += char('0' + ((x >> i) & 1));
    }
    if (r == "") r = "-";
    return r;
}

int main() {
    cout << "Enter number of variables (1 to 4): ";
    if (!(cin >> n)) return 0;
    if (n < 1 || n > 4) {
        cout << "Number of variables must be between 1 and 4\n";
        return 0;
    }
    int k;
    cout << "Enter number of minterms: ";
    cin >> k;
    cout << "Enter minterms: ";
    for (int i = 0; i < 16; i++) isMinterm[i] = false;
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        if (x >= 0 && x < (1 << n) && !isMinterm[x]) {
            isMinterm[x] = true;
            minterms.push_back(x);
        }
    }

    int rowVars = n / 2;
    int colVars = n - rowVars;
    int gray1[2] = {0, 1};
    int gray2[4] = {0, 1, 3, 2};
    int rowCount = 1 << rowVars;
    int colCount = 1 << colVars;

    cout << "\nKarnaugh Map\n";
    for (int i = 0; i < rowVars; i++) cout << char('A' + i);
    if (rowVars > 0) cout << " \\ ";
    for (int i = 0; i < colVars; i++) cout << char('A' + rowVars + i);
    cout << "\n";
    cout << string(rowVars + 3, ' ');
    for (int c = 0; c < colCount; c++) {
        int col = colVars == 2 ? gray2[c] : gray1[c];
        cout << binaryText(col, colVars) << " ";
    }
    cout << "\n";
    for (int r = 0; r < rowCount; r++) {
        int row = rowVars == 2 ? gray2[r] : (rowVars == 1 ? gray1[r] : 0);
        cout << binaryText(row, rowVars) << " | ";
        for (int c = 0; c < colCount; c++) {
            int col = colVars == 2 ? gray2[c] : gray1[c];
            int cell = (row << colVars) | col;
            cout << (isMinterm[cell] ? 1 : 0);
            for (int t = 0; t < colVars; t++) cout << " ";
        }
        cout << "\n";
    }

    vector<Imp> current;
    for (int i = 0; i < (int)minterms.size(); i++) {
        Imp im;
        im.bits = minterms[i];
        im.dash = 0;
        im.cover = 1 << minterms[i];
        current.push_back(im);
    }

    vector<Imp> primes;
    while (!current.empty()) {
        vector<int> used(current.size(), 0);
        vector<Imp> next;
        for (int i = 0; i < (int)current.size(); i++) {
            for (int j = i + 1; j < (int)current.size(); j++) {
                if (current[i].dash != current[j].dash) continue;
                int diff = current[i].bits ^ current[j].bits;
                if (diff == 0) continue;
                if (diff & (diff - 1)) continue;
                used[i] = 1;
                used[j] = 1;
                Imp im;
                im.bits = current[i].bits & ~diff;
                im.dash = current[i].dash | diff;
                im.cover = current[i].cover | current[j].cover;
                int found = 0;
                for (int t = 0; t < (int)next.size(); t++) {
                    if (next[t].bits == im.bits && next[t].dash == im.dash) {
                        next[t].cover |= im.cover;
                        found = 1;
                    }
                }
                if (!found) next.push_back(im);
            }
        }
        for (int i = 0; i < (int)current.size(); i++) {
            if (!used[i]) {
                int found = 0;
                for (int t = 0; t < (int)primes.size(); t++) {
                    if (primes[t].bits == current[i].bits && primes[t].dash == current[i].dash) found = 1;
                }
                if (!found) primes.push_back(current[i]);
            }
        }
        current = next;
    }

    int fullCover = 0;
    for (int i = 0; i < (int)minterms.size(); i++) fullCover |= 1 << minterms[i];

    vector<Imp> usedPrimes;
    if (!minterms.empty()) {
        int bestCount = 100;
        int bestLiterals = 100;
        int bestMask = 0;
        int total = 1 << primes.size();
        for (int mask = 1; mask < total; mask++) {
            int cover = 0;
            int count = 0;
            int literals = 0;
            for (int i = 0; i < (int)primes.size(); i++) {
                if (mask & (1 << i)) {
                    cover |= primes[i].cover;
                    count++;
                    literals += literalCount(primes[i]);
                }
            }
            if ((cover & fullCover) != fullCover) continue;
            if (count < bestCount || (count == bestCount && literals < bestLiterals)) {
                bestCount = count;
                bestLiterals = literals;
                bestMask = mask;
            }
        }
        for (int i = 0; i < (int)primes.size(); i++) {
            if (bestMask & (1 << i)) usedPrimes.push_back(primes[i]);
        }
    }

    cout << "\nGroups / prime implicants used:\n";
    if (usedPrimes.empty()) cout << "None\n";
    for (int i = 0; i < (int)usedPrimes.size(); i++) {
        cout << termText(usedPrimes[i]) << " covers minterms:";
        for (int m = 0; m < (1 << n); m++) {
            if (usedPrimes[i].cover & (1 << m)) cout << " " << m;
        }
        cout << "\n";
    }

    cout << "Simplified expression: F = ";
    if (minterms.empty()) {
        cout << "0\n";
    } else {
        for (int i = 0; i < (int)usedPrimes.size(); i++) {
            if (i > 0) cout << " + ";
            cout << termText(usedPrimes[i]);
        }
        cout << "\n";
    }

    cout << "\nVerification against truth table:\n";
    for (int i = 0; i < n; i++) cout << char('A' + i) << " ";
    cout << "| F Simplified\n";
    int ok = 1;
    for (int x = 0; x < (1 << n); x++) {
        for (int i = 0; i < n; i++) {
            cout << ((x >> (n - 1 - i)) & 1) << " ";
        }
        int simplified = 0;
        for (int i = 0; i < (int)usedPrimes.size(); i++) {
            if ((x & ~usedPrimes[i].dash) == usedPrimes[i].bits) simplified = 1;
        }
        int f = isMinterm[x] ? 1 : 0;
        cout << "| " << f << " " << simplified << "\n";
        if (f != simplified) ok = 0;
    }
    if (ok) cout << "Verified: simplified expression matches the truth table\n";
    else cout << "Verification failed\n";
    return 0;
}
