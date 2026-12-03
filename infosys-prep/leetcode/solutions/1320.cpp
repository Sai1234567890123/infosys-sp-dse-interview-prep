// LC 1320 Minimum Distance to Type a Word Using Two Fingers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int dist(int a, int b) {   // letters laid out 6 per row; 26 = finger not placed yet (free)
        if (a == 26 || b == 26) return 0;
        return abs(a / 6 - b / 6) + abs(a % 6 - b % 6);
    }
public:
    int minimumDistance(string word) {
        const int INF = 1e9;
        // dp[o] = min cost so far, one finger on the last typed letter, the other finger on o
        vector<int> dp(27, INF);
        dp[26] = 0;   // after the first letter the other finger is still free
        for (int i = 1; i < (int)word.size(); i++) {
            int prev = word[i - 1] - 'A', cur = word[i] - 'A';
            vector<int> nd(27, INF);
            for (int o = 0; o < 27; o++) {
                if (dp[o] == INF) continue;
                // same finger moves prev -> cur, other stays at o
                nd[o] = min(nd[o], dp[o] + dist(prev, cur));
                // other finger moves o -> cur, the finger on prev becomes the "other"
                nd[prev] = min(nd[prev], dp[o] + dist(o, cur));
            }
            dp = nd;
        }
        return *min_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int d2(int a, int b) { if (a < 0 || b < 0) return 0; return abs(a / 6 - b / 6) + abs(a % 6 - b % 6); }
int brute(const string& w) {   // try every assignment of letters to finger 0 / finger 1
    int n = w.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        int pos[2] = {-1, -1}, cost = 0;
        for (int i = 0; i < n; i++) { int f = mask >> i & 1, c = w[i] - 'A'; cost += d2(pos[f], c); pos[f] = c; }
        best = min(best, cost);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumDistance("CAKE") == 3;
    ok &= Solution().minimumDistance("HAPPY") == 6;
    if (!ok) { cout << "FAIL 1320 examples\n"; return 0; }
    mt19937 rng(53);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 10; string w(n, 'A'); for (auto& c : w) c = 'A' + rng() % 26;
        if (Solution().minimumDistance(w) != brute(w)) { ok = false; break; }
    }
    cout << (ok ? "OK 1320" : "FAIL 1320 brute") << "\n";
}
