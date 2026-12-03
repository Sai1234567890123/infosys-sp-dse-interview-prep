// LC 1223 Dice Roll Simulation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int dieSimulator(int n, vector<int>& rollMax) {
        const int MOD = 1e9 + 7;
        // dp[f][c] = sequences (of the current length) ending in face f repeated exactly c times at the end
        vector<vector<long long>> dp(6, vector<long long>(16, 0));
        for (int f = 0; f < 6; f++) dp[f][1] = 1;          // length 1
        for (int len = 2; len <= n; len++) {
            vector<long long> endsWith(6, 0);
            long long total = 0;
            for (int f = 0; f < 6; f++) {
                for (int c = 1; c <= rollMax[f]; c++) endsWith[f] = (endsWith[f] + dp[f][c]) % MOD;
                total = (total + endsWith[f]) % MOD;
            }
            vector<vector<long long>> nd(6, vector<long long>(16, 0));
            for (int f = 0; f < 6; f++) {
                nd[f][1] = (total - endsWith[f] + MOD) % MOD;  // previous roll was a different face
                for (int c = 2; c <= rollMax[f]; c++) nd[f][c] = dp[f][c - 1];  // same face once more
            }
            dp = nd;
        }
        long long ans = 0;
        for (int f = 0; f < 6; f++) for (int c = 1; c <= rollMax[f]; c++) ans = (ans + dp[f][c]) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
long long brute(int n, const vector<int>& rm) {
    long long cnt = 0; long long tot = 1; for (int i = 0; i < n; i++) tot *= 6;
    for (long long code = 0; code < tot; code++) {
        vector<int> s; long long c = code; for (int i = 0; i < n; i++) { s.push_back(c % 6); c /= 6; }
        bool good = true; int run = 0;
        for (int i = 0; i < n && good; i++) { run = (i && s[i] == s[i - 1]) ? run + 1 : 1; if (run > rm[s[i]]) good = false; }
        cnt += good;
    }
    return cnt;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<int> rm, long long exp) {
        int got = Solution().dieSimulator(n, rm);
        if (got != exp) { ok = false; cout << "FAIL 1223 got " << got << " exp " << exp << "\n"; }
    };
    chk(2, {1,1,2,2,2,3}, 34); chk(2, {1,1,1,1,1,1}, 30); chk(3, {1,1,1,2,2,3}, 181);
    mt19937 rng(79);
    for (int it = 0; it < 200; it++) {
        int n = 1 + rng() % 6; vector<int> rm(6); for (auto& x : rm) x = 1 + rng() % 4;
        chk(n, rm, brute(n, rm));
    }
    { vector<int> rm{15,15,15,15,15,15}; int r = Solution().dieSimulator(5000, rm); (void)r; }  // speed check
    cout << (ok ? "OK 1223" : "FAIL 1223") << "\n";
}
