// LC 1106 Parsing A Boolean Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool parseBoolExpr(string expression) {
        vector<char> st;   // holds operators, '(' markers and 't'/'f' values
        for (char c : expression) {
            if (c == ',') continue;
            if (c != ')') { st.push_back(c); continue; }
            // on ')': pop the operands back to '(' and count trues / falses
            int t = 0, f = 0;
            while (st.back() != '(') { (st.back() == 't' ? t : f)++; st.pop_back(); }
            st.pop_back();               // remove '('
            char op = st.back(); st.pop_back();
            bool v = op == '&' ? f == 0 : op == '|' ? t > 0 : f > 0;  // '!' has exactly one operand
            st.push_back(v ? 't' : 'f');
        }
        return st.back() == 't';
    }
};
// ---- tests ----
mt19937 rng(19);
pair<string, bool> gen(int d) {
    if (d == 0 || rng() % 3 == 0) { bool v = rng() % 2; return {v ? "t" : "f", v}; }
    int op = rng() % 3;
    if (op == 0) { auto [s, v] = gen(d - 1); return {"!(" + s + ")", !v}; }
    int cnt = rng() % 3 + 1; string s = op == 1 ? "&(" : "|("; bool v = (op == 1);
    for (int i = 0; i < cnt; i++) {
        auto [x, b] = gen(d - 1); if (i) s += ","; s += x;
        v = op == 1 ? (v && b) : (v || b);
    }
    return {s + ")", v};
}
int main() {
    bool ok = true;
    if (Solution().parseBoolExpr("&(|(f))") != false) { ok = false; cout << "FAIL 1106 ex1\n"; }
    if (Solution().parseBoolExpr("|(f,f,f,t)") != true) { ok = false; cout << "FAIL 1106 ex2\n"; }
    if (Solution().parseBoolExpr("!(&(f,t))") != true) { ok = false; cout << "FAIL 1106 ex3\n"; }
    for (int t = 0; t < 500 && ok; t++) {
        auto [s, v] = gen(4);
        if (Solution().parseBoolExpr(s) != v) { ok = false; cout << "FAIL 1106 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 1106\n";
}
