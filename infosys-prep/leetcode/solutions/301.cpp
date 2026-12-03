// LC 301 Remove Invalid Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
    set<string> res;
    // i = position, open = unmatched '(' so far, rl/rr = '(' and ')' still to remove
    void dfs(const string& s, int i, int open, int rl, int rr, string& cur) {
        if (open < 0) return;                          // more ')' than '(' so far
        if (i == (int)s.size()) {
            if (open == 0 && rl == 0 && rr == 0) res.insert(cur);
            return;
        }
        char c = s[i];
        if (c == '(' && rl > 0) dfs(s, i + 1, open, rl - 1, rr, cur);   // remove this '('
        if (c == ')' && rr > 0) dfs(s, i + 1, open, rl, rr - 1, cur);   // remove this ')'
        cur.push_back(c);                                               // keep this character
        if (c == '(') dfs(s, i + 1, open + 1, rl, rr, cur);
        else if (c == ')') dfs(s, i + 1, open - 1, rl, rr, cur);
        else dfs(s, i + 1, open, rl, rr, cur);
        cur.pop_back();
    }
public:
    vector<string> removeInvalidParentheses(string s) {
        int rl = 0, rr = 0;                            // minimum removals of each kind
        for (char c : s) {
            if (c == '(') rl++;
            else if (c == ')') { if (rl > 0) rl--; else rr++; }   // unmatched ')' must go
        }
        string cur;
        dfs(s, 0, 0, rl, rr, cur);
        return vector<string>(res.begin(), res.end());
    }
};
// ---- tests ----
bool valid(const string& s) { int b = 0; for (char c : s) { if (c == '(') b++; else if (c == ')' && --b < 0) return false; } return b == 0; }
set<string> brute(const string& s) {   // BFS by number of removals
    set<string> level{s};
    while (true) {
        set<string> good; for (auto &t : level) if (valid(t)) good.insert(t);
        if (!good.empty()) return good;
        set<string> nxt; for (auto &t : level) for (size_t i = 0; i < t.size(); i++) if (t[i] == '(' || t[i] == ')') nxt.insert(t.substr(0, i) + t.substr(i + 1));
        level = nxt;
    }
}
set<string> run(string s) { auto v = Solution().removeInvalidParentheses(s); set<string> r(v.begin(), v.end()); if (r.size() != v.size()) r.insert("DUP"); return r; }
int main() {
    bool ok = true;
    ok &= run("()())()") == set<string>({"(())()", "()()()"});
    ok &= run("(a)())()") == set<string>({"(a())()", "(a)()()"});
    ok &= run(")(") == set<string>({""});
    if (!ok) { cout << "FAIL 301 examples\n"; return 0; }
    mt19937 rng(43);
    const string al = "()()a";
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += al[rng() % 5];
        if (run(s) != brute(s)) { cout << "FAIL 301 brute " << s << "\n"; return 0; }
    }
    string big = "((((((((((a))))))))))(((((((((()";   // 20+ parentheses speed check
    run(big);
    cout << "OK 301\n";
}
