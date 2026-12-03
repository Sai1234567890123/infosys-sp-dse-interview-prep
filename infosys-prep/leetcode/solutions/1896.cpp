// LC 1896 Minimum Cost to Change the Final Value of Expression
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // An operand is summarised as (value, minimum cost to flip that value).
    pair<int,int> combine(pair<int,int> x, char op, pair<int,int> y) {
        auto [v1, c1] = x; auto [v2, c2] = y;
        if (op == '&') {
            if (v1 == 1 && v2 == 1) return {1, min(c1, c2)};          // make either side 0
            if (v1 == 0 && v2 == 0) return {0, min(c1, c2) + 1};      // '&'->'|' and flip one side
            return {0, 1};                                            // 1&0: just change '&' to '|'
        } else {
            if (v1 == 0 && v2 == 0) return {0, min(c1, c2)};          // make either side 1
            if (v1 == 1 && v2 == 1) return {1, min(c1, c2) + 1};      // '|'->'&' and flip one side
            return {1, 1};                                            // 1|0: just change '|' to '&'
        }
    }
public:
    int minOperationsToFlip(string expression) {
        // One frame per open parenthesis level: the value so far and the operator waiting for its right operand.
        struct Frame { bool has = false; pair<int,int> val; char op = 0; };
        vector<Frame> st(1);
        auto feed = [&](pair<int,int> x) {                         // left-to-right evaluation, no precedence
            Frame &f = st.back();
            if (!f.has) { f.val = x; f.has = true; }
            else f.val = combine(f.val, f.op, x);
        };
        for (char ch : expression) {
            if (ch == '(') st.push_back(Frame());
            else if (ch == ')') { auto x = st.back().val; st.pop_back(); feed(x); }
            else if (ch == '&' || ch == '|') st.back().op = ch;
            else feed({ch - '0', 1});                                  // a digit costs 1 to flip
        }
        return st.back().val.second;
    }
};
// ---- tests ----
int evalExpr(const string& e, size_t& i) {   // simple recursive evaluator
    auto atom = [&]() { if (e[i] == '(') { i++; int v = evalExpr(e, i); i++; return v; } return e[i++] - '0'; };
    int v = atom();
    while (i < e.size() && e[i] != ')') { char op = e[i++]; int w = atom(); v = op == '&' ? (v & w) : (v | w); }
    return v;
}
int ev(const string& e) { size_t i = 0; return evalExpr(e, i); }
string gen(mt19937& rng, int depth) {
    int k = 1 + rng() % 3; string s;
    for (int t = 0; t < k; t++) {
        if (t) s += (rng() % 2 ? '&' : '|');
        if (depth > 0 && rng() % 3 == 0) s += "(" + gen(rng, depth - 1) + ")"; else s += char('0' + rng() % 2);
    }
    return s;
}
int brute(const string& e) {   // try every subset of changed characters
    vector<int> pos; for (int i = 0; i < (int)e.size(); i++) if (e[i] != '(' && e[i] != ')') pos.push_back(i);
    int base = ev(e), best = INT_MAX, m = pos.size();
    for (int mask = 0; mask < (1 << m); mask++) {
        string t = e;
        for (int b = 0; b < m; b++) if (mask >> b & 1) {
            char &c = t[pos[b]];
            c = c == '0' ? '1' : c == '1' ? '0' : c == '&' ? '|' : '&';
        }
        if (ev(t) != base) best = min(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minOperationsToFlip("1&(0|1)") == 1;
    ok &= Solution().minOperationsToFlip("(0&0)&(0&0&0)") == 3;
    ok &= Solution().minOperationsToFlip("(0|(1|0&1))") == 1;
    mt19937 rng(4);
    for (int it = 0; it < 400 && ok; it++) {
        string e = gen(rng, 2);
        int cnt = 0; for (char c : e) cnt += c != '(' && c != ')';
        if (cnt > 16) continue;
        if (Solution().minOperationsToFlip(e) != brute(e)) { ok = false; cout << e << "\n"; }
    }
    cout << (ok ? "OK 1896" : "FAIL 1896") << "\n";
}
