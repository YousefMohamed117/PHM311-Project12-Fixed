#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string s;
int p;
vector<char> vars;
vector<int> vals;

int expr();

int factor() {
    if (p < (int)s.size() && (s[p] == '~' || s[p] == '!')) {
        p++;
        return !factor();
    }
    if (p < (int)s.size() && s[p] == '(') {
        p++;
        int x = expr();
        if (p < (int)s.size() && s[p] == ')') p++;
        return x;
    }
    char c = s[p++];
    for (int i = 0; i < (int)vars.size(); i++) {
        if (vars[i] == c) return vals[i];
    }
    return c - '0';
}

int term() {
    int x = factor();
    while (p < (int)s.size() && s[p] == '&') {
        p++;
        int y = factor();
        x = x && y;
    }
    return x;
}

int disj() {
    int x = term();
    while (p < (int)s.size() && s[p] == '|') {
        p++;
        int y = term();
        x = x || y;
    }
    return x;
}

int impl() {
    int x = disj();
    if (p < (int)s.size() && s[p] == '>') {
        p++;
        int y = impl();
        x = (!x) || y;
    }
    return x;
}

int expr() {
    int x = impl();
    while (p < (int)s.size() && s[p] == '=') {
        p++;
        int y = impl();
        x = (x == y);
    }
    return x;
}

int eval(string e) {
    s = e;
    p = 0;
    return expr();
}

string clean(string e) {
    string r = "";
    for (int i = 0; i < (int)e.size(); i++) {
        if (e[i] != ' ' && e[i] != '\t') r += e[i];
    }
    return r;
}

int main() {
    int n;
    cout << "Enter number of premises: ";
    if (!(cin >> n)) return 0;
    cin.ignore();
    vector<string> premises;
    for (int i = 0; i < n; i++) {
        string e;
        cout << "Enter premise " << i + 1 << ": ";
        getline(cin, e);
        premises.push_back(clean(e));
    }
    string conclusion;
    cout << "Enter conclusion: ";
    getline(cin, conclusion);
    conclusion = clean(conclusion);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (int)premises[i].size(); j++) {
            char c = premises[i][j];
            if (isalpha(c) && find(vars.begin(), vars.end(), c) == vars.end())
                vars.push_back(c);
        }
    }
    for (int j = 0; j < (int)conclusion.size(); j++) {
        char c = conclusion[j];
        if (isalpha(c) && find(vars.begin(), vars.end(), c) == vars.end())
            vars.push_back(c);
    }
    sort(vars.begin(), vars.end());
    int m = vars.size();
    vals.assign(m, 0);

    int rows = 1;
    for (int i = 0; i < m; i++) rows *= 2;

    vector<vector<int>> counterexamples;
    for (int r = 0; r < rows; r++) {
        for (int i = 0; i < m; i++) vals[i] = (r >> (m - 1 - i)) & 1;
        int allPremises = 1;
        for (int i = 0; i < n; i++) {
            if (!eval(premises[i])) allPremises = 0;
        }
        int c = eval(conclusion);
        if (allPremises && !c) counterexamples.push_back(vals);
    }

    if (counterexamples.empty()) {
        cout << "Valid argument\n";
        cout << "No counterexample exists\n";
        return 0;
    }

    cout << "Invalid argument\n";
    cout << "Counterexample assignment table:\n";
    for (int i = 0; i < m; i++) cout << vars[i] << " ";
    cout << "| ";
    for (int i = 0; i < n; i++) cout << premises[i] << " ";
    cout << "| " << conclusion << "\n";

    for (int k = 0; k < (int)counterexamples.size(); k++) {
        vals = counterexamples[k];
        for (int i = 0; i < m; i++) cout << vals[i] << " ";
        cout << "| ";
        for (int i = 0; i < n; i++) cout << eval(premises[i]) << " ";
        cout << "| " << eval(conclusion) << "\n";
        cout << "Counterexample: ";
        for (int i = 0; i < m; i++) {
            if (i > 0) cout << ", ";
            cout << vars[i] << "=" << vals[i];
        }
        cout << "\n";
    }
    return 0;
}
