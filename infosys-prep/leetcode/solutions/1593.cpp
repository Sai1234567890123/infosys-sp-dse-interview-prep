// LC 1593 Split a String Into the Max Number of Unique Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_set<string> used;
    int best = 0;
    void dfs(const string& s, int start, int pieces) {
        if (pieces + (int)s.size() - start <= best) return;   // prune: even 1-char pieces cannot beat best
        if (start == (int)s.size()) { best = pieces; return; }
        for (int end = start + 1; end <= (int)s.size(); end++) {
            string part = s.substr(start, end - start);
            if (used.count(part)) continue;                   // must stay unique
            used.insert(part);
            dfs(s, end, pieces + 1);
            used.erase(part);                                 // backtrack
        }
    }
public:
    int maxUniqueSplit(string s) {
        used.clear(); best = 0;
        dfs(s, 0, 0);
        return best;
    }
};
// ---- tests ----
int brute(const string& s) {   // every set of cut positions
    int n = s.size(), best = 0;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        set<string> seen; string cur; bool ok = true; int cnt = 0;
        for (int i = 0; i < n; i++) { cur += s[i];
            if (i == n - 1 || (mask >> i & 1)) { if (!seen.insert(cur).second) { ok = false; break; } cnt++; cur.clear(); } }
        if (ok) best = max(best, cnt);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().maxUniqueSplit("ababccc") == 5;
    ok &= Solution().maxUniqueSplit("aba") == 2;
    ok &= Solution().maxUniqueSplit("aa") == 1;
    if (!ok) { cout << "FAIL 1593 examples\n"; return 0; }
    mt19937 rng(131);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 13, k = 1 + rng() % 3; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % k;
        if (Solution().maxUniqueSplit(s) != brute(s)) { cout << "FAIL 1593 brute\n"; return 0; }
    }
    cout << "OK 1593\n";
}
