// LC 736 Parse Lisp Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
    string s;
    size_t pos;
    vector<unordered_map<string,int>> scopes;     // innermost scope is at the back

    string token() {                              // read a name or a number
        size_t start = pos;
        while (pos < s.size() && s[pos] != ' ' && s[pos] != ')') pos++;
        return s.substr(start, pos - start);
    }
    int lookup(const string& name) {              // search scopes from innermost to outermost
        for (int i = scopes.size() - 1; i >= 0; i--) {
            auto it = scopes[i].find(name);
            if (it != scopes[i].end()) return it->second;
        }
        return 0;                                 // never happens for legal input
    }
    int eval() {                                  // evaluate the expression starting at pos
        if (s[pos] != '(') {
            string t = token();
            if (isdigit(t[0]) || t[0] == '-') return stoi(t);
            return lookup(t);
        }
        pos++;                                    // skip '('
        string op = token();
        pos++;                                    // skip the space after the operator
        int result;
        if (op == "add" || op == "mult") {
            int a = eval(); pos++;                // skip space
            int b = eval();
            result = (op == "add") ? a + b : a * b;
        } else {                                  // let v1 e1 v2 e2 ... expr
            scopes.push_back({});                 // new scope for this let
            while (true) {
                // a final expression is either "(...)" or a token followed directly by ')'
                if (s[pos] == '(') { result = eval(); break; }
                size_t save = pos;
                string name = token();
                if (s[pos] == ')') { pos = save; result = eval(); break; }
                pos++;                            // skip space: name is a variable to assign
                int v = eval();
                scopes.back()[name] = v;          // assignments are sequential
                pos++;                            // skip space before the next pair or the final expr
            }
            scopes.pop_back();
        }
        pos++;                                    // skip ')'
        return result;
    }
public:
    int evaluate(string expression) {
        s = expression; pos = 0; scopes.clear();
        return eval();
    }
};
// ---- tests ----
// brute: build a random expression tree, compute its value directly, print it, and compare
mt19937 rng(163);
const vector<string> NAMES = {"x", "y", "a1", "bb"};
string gen(int depth, vector<map<string,long long>>& sc, long long& val, bool& bad) {
    auto look = [&](const string& v, long long& out) { for (int i = sc.size() - 1; i >= 0; i--) if (sc[i].count(v)) { out = sc[i][v]; return true; } return false; };
    int kind = depth <= 0 ? rng() % 2 : rng() % 5;
    if (kind == 0) { long long x = (long long)(rng() % 21) - 10; val = x; return to_string(x); }
    if (kind == 1) { for (int t = 0; t < 4; t++) { string v = NAMES[rng() % NAMES.size()]; long long o; if (look(v, o)) { val = o; return v; } } long long x = rng() % 5; val = x; return to_string(x); }
    if (kind == 2 || kind == 3) {
        long long a, b; string A = gen(depth - 1, sc, a, bad), B = gen(depth - 1, sc, b, bad);
        val = kind == 2 ? a + b : a * b; if (llabs(val) > 1000000) bad = true;
        return string("(") + (kind == 2 ? "add " : "mult ") + A + " " + B + ")";
    }
    sc.push_back({}); string out = "(let"; int k = 1 + rng() % 3;
    for (int i = 0; i < k; i++) { string v = NAMES[rng() % NAMES.size()]; long long e; string E = gen(depth - 1, sc, e, bad); sc.back()[v] = e; out += " " + v + " " + E; }
    long long r; string R = gen(depth - 1, sc, r, bad); out += " " + R + ")"; val = r; sc.pop_back();
    return out;
}
int main() {
    bool ok = true;
    ok &= Solution().evaluate("(let x 2 (mult x (let x 3 y 4 (add x y))))") == 14;
    ok &= Solution().evaluate("(let x 3 x 2 x)") == 2;
    ok &= Solution().evaluate("(let x 1 y 2 x (add x y) (add x y))") == 5;
    ok &= Solution().evaluate("(let x 2 (add (let x 3 (let x 4 x)) x))") == 6;
    ok &= Solution().evaluate("(let a1 3 b2 (add a1 1) b2)") == 4;
    ok &= Solution().evaluate("(add 1 2)") == 3;
    ok &= Solution().evaluate("-7") == -7;
    int done = 0;
    for (int it = 0; it < 3000 && ok && done < 500; it++) {
        vector<map<string,long long>> sc; long long v; bool bad = false;
        string e = gen(4, sc, v, bad);
        if (bad) continue;
        done++;
        if (Solution().evaluate(e) != v) { ok = false; cout << "mismatch " << e << "\n"; }
    }
    cout << (ok ? "OK 736" : "FAIL 736") << " (random " << done << ")\n";
}
