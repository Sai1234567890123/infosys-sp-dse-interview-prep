// LC 921 Minimum Add to Make Parentheses Valid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minAddToMakeValid(string s) {
        int open = 0;   // unmatched '(' so far
        int adds = 0;   // '(' we must insert for unmatched ')'
        for (char c : s) {
            if (c == '(') open++;
            else if (open > 0) open--;   // match with an earlier '('
            else adds++;                 // nothing to match: insert a '('
        }
        return adds + open;              // every leftover '(' needs a ')'
    }
};
// ---- tests ----
int brute(const string& s) {
    // BFS on insertions is heavy; instead: answer = len - 2 * (max matched pairs) via stack-free greedy check of all subsequences
    int n = s.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        int bal = 0; bool good = true; for (int i = 0; i < n; i++) if (m >> i & 1) { bal += s[i] == '(' ? 1 : -1; if (bal < 0) good = false; }
        if (good && bal == 0) best = max(best, __builtin_popcount(m));
    }
    return n - best;   // every character outside the longest valid subsequence needs one partner
}
int main() {
    bool ok = true;
    ok &= Solution().minAddToMakeValid("())") == 1;
    ok &= Solution().minAddToMakeValid("(((") == 3;
    mt19937 rng(921);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int k = 0; k < n; k++) s += rng() % 2 ? '(' : ')';
        if (Solution().minAddToMakeValid(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 921" : "FAIL 921") << "\n";
}
