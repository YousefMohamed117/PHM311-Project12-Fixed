#include <bits/stdc++.h>
using namespace std;

int passed = 0;
int failed = 0;

void check(string name, bool ok) {
    if (ok) {
        cout << "PASS " << name << endl;
        passed++;
    } else {
        cout << "FAIL " << name << endl;
        failed++;
    }
}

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
    bool parseExpr() { return parseEqual(); }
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
    return vector<char>(st.begin(), st.end());
}

bool isValidArgument(vector<string> premises, string conclusion) {
    vector<string> all = premises;
    all.push_back(conclusion);
    vector<char> vars = collectVars(all);
    int total = 1 << vars.size();
    for (int mask = 0; mask < total; mask++) {
        map<char, bool> val;
        for (int i = 0; i < (int)vars.size(); i++) {
            val[vars[i]] = (mask >> (vars.size() - 1 - i)) & 1;
        }
        bool premTrue = true;
        for (string p : premises) {
            if (!evalExpr(p, val)) premTrue = false;
        }
        if (premTrue && !evalExpr(conclusion, val)) return false;
    }
    return true;
}

bool areEquivalent(string e1, string e2) {
    for (int mask = 0; mask < 8; mask++) {
        map<char, bool> val;
        val['A'] = (mask >> 2) & 1;
        val['B'] = (mask >> 1) & 1;
        val['C'] = mask & 1;
        if (evalExpr(e1, val) != evalExpr(e2, val)) return false;
    }
    return true;
}

bool isSatisfiable(string e) {
    for (int mask = 0; mask < 8; mask++) {
        map<char, bool> val;
        val['A'] = (mask >> 2) & 1;
        val['B'] = (mask >> 1) & 1;
        val['C'] = mask & 1;
        if (evalExpr(e, val)) return true;
    }
    return false;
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

int extendedGcd(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int g = extendedGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

string affineEncrypt(string text, int a, int b) {
    string out = "";
    for (char c : text) {
        if (c >= 'A' && c <= 'Z') out += char('A' + (a * (c - 'A') + b) % 26);
        else if (c >= 'a' && c <= 'z') out += char('a' + (a * (c - 'a') + b) % 26);
        else out += c;
    }
    return out;
}

string affineDecrypt(string text, int a, int b) {
    int inv = modInverse(a, 26);
    string out = "";
    for (char c : text) {
        if (c >= 'A' && c <= 'Z') {
            int x = (inv * ((c - 'A') - b)) % 26;
            if (x < 0) x += 26;
            out += char('A' + x);
        } else if (c >= 'a' && c <= 'z') {
            int x = (inv * ((c - 'a') - b)) % 26;
            if (x < 0) x += 26;
            out += char('a' + x);
        } else out += c;
    }
    return out;
}

string simplifyKmap(vector<int> minterms) {
    sort(minterms.begin(), minterms.end());
    vector<char> vars = {'A', 'B', 'C'};
    for (int i = 0; i < 3; i++) {
        for (int v = 0; v <= 1; v++) {
            vector<int> expected;
            for (int m = 0; m < 8; m++) {
                int bit = (m >> (2 - i)) & 1;
                if (bit == v) expected.push_back(m);
            }
            if (expected == minterms) {
                if (v == 1) return string(1, vars[i]);
                return "~" + string(1, vars[i]);
            }
        }
    }
    if (minterms.size() == 8) return "1";
    if (minterms.empty()) return "0";
    string out = "";
    for (int k = 0; k < (int)minterms.size(); k++) {
        int m = minterms[k];
        if (k > 0) out += " | ";
        out += "(";
        for (int i = 0; i < 3; i++) {
            int bit = (m >> (2 - i)) & 1;
            if (i > 0) out += " & ";
            if (!bit) out += "~";
            out += vars[i];
        }
        out += ")";
    }
    return out;
}

int main() {
    check("logic evaluator AND OR NOT", evalExpr("A & ~B", {{'A', true}, {'B', false}}) == true);
    check("logic evaluator implication false case", evalExpr("A > B", {{'A', true}, {'B', false}}) == false);
    check("logic evaluator biconditional", evalExpr("A = B", {{'A', true}, {'B', true}}) == true);
    check("logic evaluator parentheses", evalExpr("!(A | B)", {{'A', false}, {'B', false}}) == true);
    check("valid argument modus ponens", isValidArgument({"A > B", "A"}, "B") == true);
    check("invalid argument affirming consequent", isValidArgument({"A > B", "B"}, "A") == false);
    check("valid argument hypothetical syllogism", isValidArgument({"A > B", "B > C"}, "A > C") == true);
    check("equivalence De Morgan", areEquivalent("~(A & B)", "~A | ~B") == true);
    check("equivalence not equivalent", areEquivalent("A & B", "A | B") == false);
    check("equivalence implication form", areEquivalent("A > B", "~A | B") == true);
    check("satisfiable expression", isSatisfiable("A & ~A") == false && isSatisfiable("A | B") == true);
    check("affine inverse of 5 mod 26", modInverse(5, 26) == 21);
    check("affine inverse property", (7 * modInverse(7, 26)) % 26 == 1);
    check("affine encrypt known value", affineEncrypt("HELLO", 5, 8) == "RCLLA");
    check("affine decrypt known value", affineDecrypt("RCLLA", 5, 8) == "HELLO");
    check("affine roundtrip", affineDecrypt(affineEncrypt("Hello World", 7, 3), 7, 3) == "Hello World");
    check("gcd euclid method", gcdEuclid(48, 18) == 6);
    check("gcd subtraction method", gcdSubtraction(48, 18) == 6);
    check("gcd methods agree", gcdEuclid(1071, 462) == gcdSubtraction(1071, 462) && gcdEuclid(1071, 462) == 21);
    check("gcd with zero", gcdEuclid(0, 9) == 9 && gcdSubtraction(0, 9) == 9);
    int x, y;
    int g = extendedGcd(30, 18, x, y);
    check("extended Euclid identity", g == 6 && 30 * x + 18 * y == g);
    int x2, y2;
    int g2 = extendedGcd(1071, 462, x2, y2);
    check("extended Euclid identity 2", 1071 * x2 + 462 * y2 == g2);
    check("K-map minterms 1 3 5 7 is C", simplifyKmap({1, 3, 5, 7}) == "C");
    check("K-map single literal length", simplifyKmap({1, 3, 5, 7}).size() == 1);
    cout << "Summary: " << passed << " passed, " << failed << " failed" << endl;
    if (failed > 0) return 1;
    return 0;
}
