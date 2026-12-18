#include <bits/stdc++.h>
using namespace std;

string removeSpaces(string s) {
    string t = "";
    for (char c : s) {
        if (c != ' ' && c != '\t') t += c;
    }
    return t;
}

struct Parser {
    string s;
    int pos;
    map<char, bool> val;
    Parser(string str, map<char, bool> v) {
        s = removeSpaces(str);
        pos = 0;
        val = v;
    }
    bool parseExpr() {
        return parseEqual();
    }
    bool parseEqual() {
        bool left = parseImplies();
        while (pos < (int)s.size() && s[pos] == '=') {
            pos++;
            bool right = parseImplies();
            left = (left == right);
        }
        return left;
    }
    bool parseImplies() {
        bool left = parseOr();
        while (pos < (int)s.size() && s[pos] == '>') {
            pos++;
            bool right = parseOr();
            left = (!left || right);
        }
        return left;
    }
    bool parseOr() {
        bool left = parseAnd();
        while (pos < (int)s.size() && s[pos] == '|') {
            pos++;
            bool right = parseAnd();
            left = (left || right);
        }
        return left;
    }
    bool parseAnd() {
        bool left = parseNot();
        while (pos < (int)s.size() && s[pos] == '&') {
            pos++;
            bool right = parseNot();
            left = (left && right);
        }
        return left;
    }
    bool parseNot() {
        if (pos < (int)s.size() && (s[pos] == '~' || s[pos] == '!')) {
            pos++;
            return !parseNot();
        }
        return parseAtom();
    }
    bool parseAtom() {
        if (pos < (int)s.size() && s[pos] == '(') {
            pos++;
            bool v = parseExpr();
            if (pos < (int)s.size() && s[pos] == ')') pos++;
            return v;
        }
        if (pos < (int)s.size() && isalpha((unsigned char)s[pos])) {
            char c = toupper((unsigned char)s[pos]);
            pos++;
            if (val.count(c)) return val[c];
            return false;
        }
        if (pos < (int)s.size() && (s[pos] == '0' || s[pos] == '1')) {
            bool v = (s[pos] == '1');
            pos++;
            return v;
        }
        pos++;
        return false;
    }
};

bool evalExpr(string expr, map<char, bool> val) {
    Parser p(expr, val);
    return p.parseExpr();
}

vector<char> collectVars(vector<string> exprs) {
    set<char> st;
    for (string e : exprs) {
        for (char c : e) {
            if (isalpha((unsigned char)c)) st.insert(toupper((unsigned char)c));
        }
    }
    vector<char> v(st.begin(), st.end());
    return v;
}

int modInverse(int a, int m) {
    a = ((a % m) + m) % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

int gcdEuclid(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int gcdSubtraction(int a, int b) {
    a = abs(a);
    b = abs(b);
    if (a == 0) return b;
    if (b == 0) return a;
    while (a != b) {
        if (a > b) a = a - b;
        else b = b - a;
    }
    return a;
}

string affineEncrypt(string text, int a, int b) {
    string out = "";
    for (char c : text) {
        if (c >= 'A' && c <= 'Z') {
            int x = c - 'A';
            int y = (a * x + b) % 26;
            out += char('A' + y);
        } else if (c >= 'a' && c <= 'z') {
            int x = c - 'a';
            int y = (a * x + b) % 26;
            out += char('a' + y);
        } else {
            out += c;
        }
    }
    return out;
}

string affineDecrypt(string text, int a, int b) {
    int inv = modInverse(a, 26);
    string out = "";
    for (char c : text) {
        if (c >= 'A' && c <= 'Z') {
            int y = c - 'A';
            int x = (inv * (y - b)) % 26;
            if (x < 0) x += 26;
            out += char('A' + x);
        } else if (c >= 'a' && c <= 'z') {
            int y = c - 'a';
            int x = (inv * (y - b)) % 26;
            if (x < 0) x += 26;
            out += char('a' + x);
        } else {
            out += c;
        }
    }
    return out;
}

void taskArgument() {
    int n;
    cout << "Enter number of premises: ";
    if (!(cin >> n)) return;
    cin.ignore();
    vector<string> premises;
    for (int i = 0; i < n; i++) {
        string line;
        cout << "Premise " << i + 1 << ": ";
        getline(cin, line);
        premises.push_back(line);
    }
    string conclusion;
    cout << "Conclusion: ";
    getline(cin, conclusion);
    vector<string> all = premises;
    all.push_back(conclusion);
    vector<char> vars = collectVars(all);
    int total = 1 << vars.size();
    bool valid = true;
    map<char, bool> counter;
    for (int mask = 0; mask < total; mask++) {
        map<char, bool> val;
        for (int i = 0; i < (int)vars.size(); i++) {
            val[vars[i]] = (mask >> (vars.size() - 1 - i)) & 1;
        }
        bool premTrue = true;
        for (string p : premises) {
            if (!evalExpr(p, val)) premTrue = false;
        }
        bool conc = evalExpr(conclusion, val);
        if (premTrue && !conc) {
            valid = false;
            counter = val;
            break;
        }
    }
    if (valid) {
        cout << "Valid argument" << endl;
    } else {
        cout << "Invalid argument" << endl;
        cout << "Counterexample:";
        for (char v : vars) {
            cout << " " << v << "=" << counter[v];
        }
        cout << endl;
    }
}

void taskBoolean() {
    cin.ignore();
    string e1, e2;
    cout << "Enter first expression (A B C, use & | > = ~ !): ";
    getline(cin, e1);
    cout << "Enter second expression: ";
    getline(cin, e2);
    vector<char> vars = {'A', 'B', 'C'};
    bool equivalent = true;
    bool sat1 = false, sat2 = false;
    bool taut1 = true, taut2 = true;
    for (int mask = 0; mask < 8; mask++) {
        map<char, bool> val;
        val['A'] = (mask >> 2) & 1;
        val['B'] = (mask >> 1) & 1;
        val['C'] = mask & 1;
        bool v1 = evalExpr(e1, val);
        bool v2 = evalExpr(e2, val);
        if (v1 != v2) equivalent = false;
        if (v1) sat1 = true;
        else taut1 = false;
        if (v2) sat2 = true;
        else taut2 = false;
        cout << "A=" << val['A'] << " B=" << val['B'] << " C=" << val['C'];
        cout << "  first=" << v1 << "  second=" << v2 << endl;
    }
    cout << (equivalent ? "Equivalent" : "Not equivalent") << endl;
    cout << "First: " << (taut1 ? "tautology" : (sat1 ? "satisfiable" : "contradiction")) << endl;
    cout << "Second: " << (taut2 ? "tautology" : (sat2 ? "satisfiable" : "contradiction")) << endl;
    (void)vars;
}

void taskAffine() {
    int a, b, choice;
    cout << "Enter a: ";
    cin >> a;
    cout << "Enter b: ";
    cin >> b;
    if (gcdEuclid(a, 26) != 1) {
        cout << "Invalid a, gcd(a,26) must be 1" << endl;
        return;
    }
    cout << "1 Encrypt" << endl;
    cout << "2 Decrypt" << endl;
    cout << "Choice: ";
    cin >> choice;
    cin.ignore();
    string text;
    cout << "Enter text: ";
    getline(cin, text);
    if (choice == 1) {
        cout << "Encrypted: " << affineEncrypt(text, a, b) << endl;
    } else if (choice == 2) {
        cout << "Decrypted: " << affineDecrypt(text, a, b) << endl;
    } else {
        cout << "Invalid choice" << endl;
    }
}

void taskGcd() {
    int a, b;
    cout << "Enter first number: ";
    cin >> a;
    cout << "Enter second number: ";
    cin >> b;
    int x = abs(a), y = abs(b);
    cout << "Method 1 Euclidean algorithm:" << endl;
    int p = x, q = y;
    while (q != 0) {
        cout << p << " = " << (p / q) << " * " << q << " + " << (p % q) << endl;
        int r = p % q;
        p = q;
        q = r;
    }
    cout << "GCD = " << gcdEuclid(a, b) << endl;
    cout << "Method 2 Subtraction:" << endl;
    p = x;
    q = y;
    if (p == 0 || q == 0) {
        cout << "GCD = " << gcdSubtraction(a, b) << endl;
    } else {
        while (p != q) {
            cout << p << ", " << q << endl;
            if (p > q) p = p - q;
            else q = q - p;
        }
        cout << p << ", " << q << endl;
        cout << "GCD = " << gcdSubtraction(a, b) << endl;
    }
}

int main() {
    int choice;
    while (true) {
        cout << endl;
        cout << "PHM311 Project 12" << endl;
        cout << "1 Valid/Invalid argument check" << endl;
        cout << "2 Boolean equivalence/satisfiable" << endl;
        cout << "3 Affine encrypt/decrypt" << endl;
        cout << "4 GCD two methods" << endl;
        cout << "0 Exit" << endl;
        cout << "Choice: ";
        if (!(cin >> choice)) break;
        if (choice == 0) break;
        else if (choice == 1) taskArgument();
        else if (choice == 2) taskBoolean();
        else if (choice == 3) taskAffine();
        else if (choice == 4) taskGcd();
        else cout << "Invalid choice" << endl;
    }
    cout << "Bye" << endl;
    return 0;
}
