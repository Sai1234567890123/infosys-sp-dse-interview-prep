// LC 1096 Brace Expansion II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    string e;
    int pos = 0;
    // expr := term (',' term)*        -> union of the terms
    set<string> parseExpr() {
        set<string> res = parseTerm();
        while (pos < (int)e.size() && e[pos] == ',') {
            pos++;
            for (auto& w : parseTerm()) res.insert(w);
        }
        return res;
    }
    // term := factor factor ...       -> concatenation (cartesian product)
    set<string> parseTerm() {
        set<string> res = {""};
        while (pos < (int)e.size() && (e[pos] == '{' || isalpha(e[pos]))) {
            set<string> f;
            if (e[pos] == '{') { pos++; f = parseExpr(); pos++; }   // skip '{' ... '}'
            else f = {string(1, e[pos++])};                          // single letter
            set<string> nxt;
            for (auto& a : res) for (auto& b : f) nxt.insert(a + b);
            res = nxt;
        }
        return res;
    }
public:
    vector<string> braceExpansionII(string expression) {
        e = expression; pos = 0;
        set<string> s = parseExpr();
        return vector<string>(s.begin(), s.end());    // std::set is already sorted and unique
    }
};
// ---- tests ----
mt19937 rng(22);
// generate a random expression together with the set it denotes
pair<string, set<string>> gen(int depth) {
    int kind = depth == 0 ? 0 : rng() % 3;
    if (kind == 0) { string c(1, 'a' + rng() % 3); return {c, {c}}; }
    if (kind == 1) {   // {e1,e2,...}
        int k = rng() % 3 + 1; string s = "{"; set<string> u;
        for (int i = 0; i < k; i++) { auto [x, st] = gen(depth - 1); s += (i ? "," : "") + x; u.insert(st.begin(), st.end()); }
        return {s + "}", u};
    }
    auto [x, A] = gen(depth - 1); auto [y, B] = gen(depth - 1);   // concatenation
    set<string> r; for (auto& a : A) for (auto& b : B) r.insert(a + b);
    return {x + y, r};
}
int main() {
    bool ok = true;
    if (Solution().braceExpansionII("{a,b}{c,{d,e}}") != vector<string>{"ac","ad","ae","bc","bd","be"}) { ok = false; cout << "FAIL 1096 ex1\n"; }
    if (Solution().braceExpansionII("{{a,z},a{b,c},{ab,z}}") != vector<string>{"a","ab","ac","z"}) { ok = false; cout << "FAIL 1096 ex2\n"; }
    for (int t = 0; t < 400 && ok; t++) {
        auto [s, st] = gen(rng() % 4);
        if (s.size() > 60) continue;
        if (Solution().braceExpansionII(s) != vector<string>(st.begin(), st.end())) { ok = false; cout << "FAIL 1096 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 1096\n";
}
