// LC 920 Number of Music Playlists
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numMusicPlaylists(int n, int goal, int k) {
        const long long MOD = 1e9 + 7;
        // dp[i][j] = playlists of length i using exactly j distinct songs
        vector<vector<long long>> dp(goal + 1, vector<long long>(n + 1, 0));
        dp[0][0] = 1;
        for (int i = 1; i <= goal; i++)
            for (int j = 1; j <= min(i, n); j++) {
                dp[i][j] = dp[i - 1][j - 1] * (n - j + 1) % MOD;          // play a new song
                if (j > k) dp[i][j] = (dp[i][j] + dp[i - 1][j] * (j - k)) % MOD;  // replay one not in last k
            }
        return dp[goal][n];
    }
};
// ---- tests ----
int brute(int n, int goal, int k) {
    vector<int> p(goal, 0); int cnt = 0;
    function<void(int)> go = [&](int i) {
        if (i == goal) { set<int> st(p.begin(), p.end()); cnt += (int)st.size() == n; return; }
        for (int s = 0; s < n; s++) { bool good = true; for (int j = max(0, i - k); j < i; j++) if (p[j] == s) good = false;
            if (good) { p[i] = s; go(i + 1); } }
    };
    go(0); return cnt;
}
int main() {
    bool ok = true; Solution s;
    ok &= s.numMusicPlaylists(3, 3, 1) == 6; ok &= s.numMusicPlaylists(2, 3, 0) == 6; ok &= s.numMusicPlaylists(2, 3, 1) == 2;
    for (int n = 1; n <= 4; n++) for (int goal = n; goal <= 6; goal++) for (int k = 0; k < n; k++) ok &= s.numMusicPlaylists(n, goal, k) == brute(n, goal, k);
    cout << (ok ? "OK 920" : "FAIL 920") << endl;
}
