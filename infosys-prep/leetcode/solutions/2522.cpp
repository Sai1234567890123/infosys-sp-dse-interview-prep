// LC 2522 Partition String Into Substrings With Values at Most K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumPartition(string s, int k) {
        int parts = 1;
        long long cur = 0;                         // value of the current piece
        for (char c : s) {
            int d = c - '0';
            if (d > k) return -1;                  // a single digit already too big
            if (cur * 10 + d > k) { parts++; cur = d; }   // cannot extend: start a new piece
            else cur = cur * 10 + d;               // extending as long as possible is optimal
        }
        return parts;
    }
};
// ---- tests ----
int brute(string s, int k) {                       // DP over all cut positions
    int n = s.size(); const int INF = 1e9; vector<int> dp(n + 1, INF); dp[0] = 0;
    for (int i = 0; i < n; i++) if (dp[i] < INF) { long long v = 0;
        for (int j = i; j < n; j++) { v = v * 10 + (s[j] - '0'); if (v > k) break; dp[j + 1] = min(dp[j + 1], dp[i] + 1); } }
    return dp[n] >= INF ? -1 : dp[n];
}
int main() {
    bool ok = true;
    ok &= Solution().minimumPartition("165462", 60) == 4;
    ok &= Solution().minimumPartition("238182", 5) == -1;
    mt19937 rng(137);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string s(n, '1'); for (auto& c : s) c = char('1' + rng() % 9);
        int k = 1 + rng() % 1000;
        if (Solution().minimumPartition(s, k) != brute(s, k)) ok = false;
    }
    ok &= Solution().minimumPartition(string(100000, '9'), 1000000000) == 11112;
    cout << (ok ? "OK 2522" : "FAIL 2522") << "\n";
}
