// LC 691 Stickers to Spell Word
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minStickers(vector<string>& stickers, string target) {
        int n = target.size(), full = (1 << n) - 1;
        vector<array<int, 26>> cnt(stickers.size());           // letter counts of each sticker
        for (size_t i = 0; i < stickers.size(); i++) {
            cnt[i].fill(0);
            for (char c : stickers[i]) cnt[i][c - 'a']++;
        }
        // dp[mask] = fewest stickers to cover the target positions in mask
        vector<int> dp(1 << n, INT_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < full; mask++) {               // masks only grow, so increasing order works
            if (dp[mask] == INT_MAX) continue;
            int first = 0;
            while (mask >> first & 1) first++;                  // first uncovered position
            for (size_t i = 0; i < stickers.size(); i++) {
                if (!cnt[i][target[first] - 'a']) continue;     // some sticker must cover it; try only those
                array<int, 26> left = cnt[i];
                int nm = mask;
                for (int p = 0; p < n; p++)                     // use the sticker's letters on uncovered spots
                    if (!(nm >> p & 1) && left[target[p] - 'a'] > 0) { left[target[p] - 'a']--; nm |= 1 << p; }
                dp[nm] = min(dp[nm], dp[mask] + 1);
            }
        }
        return dp[full] == INT_MAX ? -1 : dp[full];
    }
};
// ---- tests ----
map<string, int> memo;
int bruteRec(vector<string>& st, const string& rem) {   // rem = sorted letters still needed
    if (rem.empty()) return 0;
    auto it = memo.find(rem); if (it != memo.end()) return it->second;
    int best = INT_MAX;
    for (auto &s : st) {
        if (s.find(rem[0]) == string::npos) continue;
        string r = rem; for (char c : s) { auto p = r.find(c); if (p != string::npos) r.erase(p, 1); }
        int sub = bruteRec(st, r); if (sub != INT_MAX) best = min(best, sub + 1);
    }
    return memo[rem] = best;
}
int main() {
    bool ok = true;
    { vector<string> s{"with","example","science"}; ok &= Solution().minStickers(s, "thehat") == 3; }
    { vector<string> s{"notice","possible"}; ok &= Solution().minStickers(s, "basicbasic") == -1; }
    if (!ok) { cout << "FAIL 691 examples\n"; return 0; }
    mt19937 rng(113);
    for (int it = 0; it < 300; it++) {
        int ns = 1 + rng() % 5; vector<string> s(ns); for (auto &w : s) { int len = 1 + rng() % 5; for (int i = 0; i < len; i++) w += char('a' + rng() % 6); }
        int tl = 1 + rng() % 10; string t; for (int i = 0; i < tl; i++) t += char('a' + rng() % 6);
        memo.clear(); string srt = t; sort(srt.begin(), srt.end()); int b = bruteRec(s, srt); if (b == INT_MAX) b = -1;
        if (Solution().minStickers(s, t) != b) { cout << "FAIL 691 brute\n"; return 0; }
    }
    cout << "OK 691\n";
}
