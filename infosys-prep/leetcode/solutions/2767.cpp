// LC 2767 Partition String Into Minimum Beautiful Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumBeautifulSubstrings(string s) {
        int n = s.size();
        auto isPow5 = [](long long v) {            // v > 0 and a power of 5?
            if (v <= 0) return false;
            while (v % 5 == 0) v /= 5;
            return v == 1;
        };
        const int INF = 1e9;
        vector<int> dp(n + 1, INF);                // dp[i] = min pieces for prefix s[0..i)
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            if (dp[i] == INF || s[i] == '0') continue;   // a piece may not start with '0'
            long long v = 0;
            for (int j = i; j < n; j++) {          // piece s[i..j]
                v = v * 2 + (s[j] - '0');
                if (isPow5(v)) dp[j + 1] = min(dp[j + 1], dp[i] + 1);
            }
        }
        return dp[n] == INF ? -1 : dp[n];
    }
};
// ---- tests ----
int brute(const string& s) { // try every way to cut the string
    int n = s.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        bool ok = true; int cnt = 0, st = 0;
        for (int i = 0; i < n && ok; i++) {
            if (i == n - 1 || (mask >> i & 1)) {
                string t = s.substr(st, i - st + 1); st = i + 1; cnt++;
                if (t[0] == '0') { ok = false; break; }
                long long v = stoll(t, nullptr, 2); while (v % 5 == 0) v /= 5;
                if (v != 1) ok = false;
            }
        }
        if (ok) best = min(best, cnt);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    vector<string> in = {"1011", "111", "0"}; vector<int> out = {2, 3, -1};
    for (int i = 0; i < 3; i++) if (Solution().minimumBeautifulSubstrings(in[i]) != out[i]) { ok = false; cout << "FAIL 2767 ex" << i + 1 << "\n"; }
    mt19937 rng(1);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 15 + 1; string s(n, '0'); for (auto& c : s) c = (rng() % 3 ? '1' : '0');
        if (Solution().minimumBeautifulSubstrings(s) != brute(s)) { ok = false; cout << "FAIL 2767 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 2767\n";
}
