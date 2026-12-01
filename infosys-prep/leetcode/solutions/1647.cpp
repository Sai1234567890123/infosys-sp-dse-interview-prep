// LC 1647 Minimum Deletions to Make Character Frequencies Unique
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDeletions(string s) {
        vector<int> f(26, 0);
        for (char c : s) f[c - 'a']++;
        sort(f.rbegin(), f.rend());                 // largest frequency first
        int del = 0, allowed = INT_MAX;             // highest frequency still free
        for (int x : f) {
            if (x == 0) break;
            int keep = min(x, allowed);             // push down to the next free value
            del += x - keep;
            allowed = max(keep - 1, 0);             // 0 can be shared by any number of letters
        }
        return del;
    }
};
// ---- tests ----
int brute(string s) {
    map<char, int> m; for (char c : s) m[c]++;
    vector<int> f; for (auto& p : m) f.push_back(p.second);
    int best = INT_MAX; vector<int> g(f.size());
    function<void(int, int)> rec = [&](int i, int del) {
        if (i == (int)f.size()) {
            set<int> seen; for (int x : g) if (x) { if (seen.count(x)) return; seen.insert(x); }
            best = min(best, del); return;
        }
        for (int v = 0; v <= f[i]; v++) { g[i] = v; rec(i + 1, del + f[i] - v); }
    };
    rec(0, 0); return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minDeletions("aab") == 0;
    ok &= Solution().minDeletions("aaabbbcc") == 2;
    ok &= Solution().minDeletions("ceabaacb") == 2;
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        if (Solution().minDeletions(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1647" : "FAIL 1647") << "\n";
}
