// LC 3320 Count The Number of Winning Sequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countWinningSequences(string s) {
        const int MOD = 1e9 + 7;
        int n = s.size(), off = n;                  // score difference (Bob - Alice) in [-n, n]
        auto id = [](char c) { return c == 'F' ? 0 : c == 'W' ? 1 : 2; };
        // F beats E, W beats F, E beats W  ->  b beats a  iff  a == (b + 2) % 3
        auto gain = [](int b, int a) { return a == (b + 2) % 3 ? 1 : (b == (a + 2) % 3 ? -1 : 0); };
        // dp[last][diff + off] = number of Bob prefixes ending in creature 'last' with that difference
        vector<vector<long long>> dp(3, vector<long long>(2 * n + 1, 0));
        int a0 = id(s[0]);
        for (int b = 0; b < 3; b++) dp[b][off + gain(b, a0)] = 1;
        for (int i = 1; i < n; i++) {
            int a = id(s[i]);
            vector<vector<long long>> nd(3, vector<long long>(2 * n + 1, 0));
            for (int last = 0; last < 3; last++)
                for (int d = 0; d <= 2 * n; d++) {
                    if (!dp[last][d]) continue;
                    for (int b = 0; b < 3; b++) {
                        if (b == last) continue;    // Bob never repeats a creature
                        int nd2 = d + gain(b, a);
                        nd[b][nd2] = (nd[b][nd2] + dp[last][d]) % MOD;
                    }
                }
            dp = move(nd);
        }
        long long ans = 0;
        for (int b = 0; b < 3; b++)
            for (int d = off + 1; d <= 2 * n; d++) ans += dp[b][d];   // strictly positive difference
        return ans % MOD;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), total = 1, cnt = 0; for (int i = 0; i < n; i++) total *= 3;
    auto id = [](char c) { return c == 'F' ? 0 : c == 'W' ? 1 : 2; };
    for (int code = 0; code < total; code++) {
        vector<int> b(n); int c = code; for (int i = 0; i < n; i++) { b[i] = c % 3; c /= 3; }
        bool okSeq = true; for (int i = 1; i < n; i++) if (b[i] == b[i-1]) okSeq = false;
        if (!okSeq) continue;
        int bob = 0, al = 0;
        for (int i = 0; i < n; i++) { int a = id(s[i]); if (a == (b[i] + 2) % 3) bob++; else if (b[i] == (a + 2) % 3) al++; }
        if (bob > al) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    ok &= Solution().countWinningSequences("FFF") == 3;
    ok &= Solution().countWinningSequences("FWEFW") == 18;
    if (!ok) { cout << "FAIL 3320 examples\n"; return 0; }
    mt19937 rng(11);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 8; string s(n, 'F'); for (auto& c : s) c = "FWE"[rng() % 3];
        if (Solution().countWinningSequences(s) != brute(s)) { cout << "FAIL 3320 brute " << s << "\n"; return 0; }
    }
    cout << "OK 3320\n";
}
