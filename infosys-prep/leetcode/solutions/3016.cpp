// LC 3016 Minimum Number of Pushes to Type Word II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumPushes(string word) {
        vector<int> f(26, 0);
        for (char c : word) f[c - 'a']++;
        sort(f.rbegin(), f.rend());               // most frequent letters first
        int total = 0;
        for (int i = 0; i < 26; i++)
            total += f[i] * (i / 8 + 1);          // 8 keys: first 8 letters cost 1 push, next 8 cost 2, ...
        return total;
    }
};
// ---- tests ----
int brute(const string& w) { // DP over subsets: assign letters to slots in order of slot cost
    map<char,int> m; for (char c : w) m[c]++; vector<int> f; for (auto& [c, v] : m) f.push_back(v);
    int k = f.size(); vector<int> dp(1 << k, INT_MAX); dp[0] = 0;
    for (int mask = 0; mask < (1 << k); mask++) { if (dp[mask] == INT_MAX) continue; int slot = __builtin_popcount(mask);
        for (int i = 0; i < k; i++) if (!(mask >> i & 1)) dp[mask | 1 << i] = min(dp[mask | 1 << i], dp[mask] + f[i] * (slot / 8 + 1)); }
    return dp[(1 << k) - 1];
}
int main() {
    bool ok = true;
    vector<string> in = {"abcde","xyzxyzxyzxyz","aabbccddeeffgghhiiiiii"}; vector<int> out = {5,12,24};
    for (int i = 0; i < 3; i++) if (Solution().minimumPushes(in[i]) != out[i]) { ok = false; cout << "FAIL 3016 ex" << i + 1 << "\n"; }
    mt19937 rng(30);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 30 + 1, a = rng() % 12 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % a);
        if (Solution().minimumPushes(s) != brute(s)) { ok = false; cout << "FAIL 3016 brute\n"; }
    }
    if (ok) cout << "OK 3016\n";
}
