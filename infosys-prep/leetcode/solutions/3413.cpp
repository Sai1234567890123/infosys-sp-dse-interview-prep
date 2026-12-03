// LC 3413 Maximum Coins From K Consecutive Bags
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // best window of k bags that STARTS at the left end of some segment (segments sorted by l)
    long long bestFromLeft(vector<array<long long,3>>& seg, long long k) {
        long long best = 0, full = 0;                // full = coins of segments i..j-1, all inside the window
        int n = seg.size();
        for (int i = 0, j = 0; i < n; i++) {
            if (j < i) { j = i; full = 0; }          // nothing from before is inside this window
            long long end = seg[i][0] + k - 1;       // window [l_i, l_i + k - 1]
            while (j < n && seg[j][1] <= end) { full += (seg[j][1] - seg[j][0] + 1) * seg[j][2]; j++; }
            long long part = 0;                      // segment j may stick out on the right
            if (j < n && seg[j][0] <= end) part = (end - seg[j][0] + 1) * seg[j][2];
            best = max(best, full + part);
            if (j > i) full -= (seg[i][1] - seg[i][0] + 1) * seg[i][2];   // segment i drops out
        }
        return best;
    }
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        vector<array<long long,3>> seg;
        for (auto& c : coins) seg.push_back({c[0], c[1], c[2]});
        sort(seg.begin(), seg.end());
        long long a = bestFromLeft(seg, k);
        // an optimal window starts at some l_i or ends at some r_i; mirror coordinates for the second case
        for (auto& s : seg) { long long l = -s[1], r = -s[0]; s[0] = l; s[1] = r; }
        sort(seg.begin(), seg.end());
        return max(a, bestFromLeft(seg, k));
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& coins, int k) {
    long long best = 0;
    for (int s = -k; s <= 60; s++) {
        long long sum = 0;
        for (auto& c : coins) { int lo = max(c[0], s), hi = min(c[1], s + k - 1); if (lo <= hi) sum += (long long)(hi - lo + 1) * c[2]; }
        best = max(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{8,10,1},{1,3,2},{5,6,4}}; ok &= Solution().maximumCoins(c, 4) == 10; }
    { vector<vector<int>> c{{1,10,3}}; ok &= Solution().maximumCoins(c, 2) == 6; }
    if (!ok) { cout << "FAIL 3413 examples\n"; return 0; }
    mt19937 rng(31);
    for (int it = 0; it < 500; it++) {
        vector<vector<int>> c; int pos = 1 + rng() % 3;
        int m = 1 + rng() % 6;
        for (int i = 0; i < m && pos <= 40; i++) { int len = rng() % 5; c.push_back({pos, pos + len, 1 + (int)(rng() % 9)}); pos += len + 1 + rng() % 4; }
        shuffle(c.begin(), c.end(), rng);
        int k = 1 + rng() % 15;
        if (Solution().maximumCoins(c, k) != brute(c, k)) { cout << "FAIL 3413 brute\n"; return 0; }
    }
    cout << "OK 3413\n";
}
