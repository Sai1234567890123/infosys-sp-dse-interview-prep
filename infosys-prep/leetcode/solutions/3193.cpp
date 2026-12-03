// LC 3193 Count the Number of Inversions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfPermutations(int n, vector<vector<int>>& requirements) {
        const long long MOD = 1e9 + 7;
        vector<int> need(n, -1);                 // need[e] = required inversions of prefix [0..e]
        int maxC = 0;
        for (auto& r : requirements) { need[r[0]] = r[1]; maxC = max(maxC, r[1]); }
        // dp[c] = number of relative orders of the current prefix having exactly c inversions
        vector<long long> dp(maxC + 1, 0);
        dp[0] = 1;
        if (need[0] > 0) return 0;
        for (int i = 1; i < n; i++) {
            // element i can be placed at any of i+1 ranks among the prefix, adding 0..i inversions
            vector<long long> pre(maxC + 2, 0), nd(maxC + 1, 0);
            for (int c = 0; c <= maxC; c++) pre[c + 1] = (pre[c] + dp[c]) % MOD;
            for (int c = 0; c <= maxC; c++) {
                int lo = max(0, c - i);          // nd[c] = sum dp[c-i .. c] via prefix sums
                nd[c] = (pre[c + 1] - pre[lo] + MOD) % MOD;
            }
            if (need[i] != -1)                   // keep only the required count at this end index
                for (int c = 0; c <= maxC; c++) if (c != need[i]) nd[c] = 0;
            dp = nd;
        }
        return dp[need[n - 1]];
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& req) {
    vector<int> p(n); iota(p.begin(), p.end(), 0); int cnt = 0;
    do {
        bool good = true;
        for (auto& r : req) {
            int inv = 0; for (int i = 0; i <= r[0]; i++) for (int j = i + 1; j <= r[0]; j++) inv += p[i] > p[j];
            if (inv != r[1]) good = false;
        }
        cnt += good;
    } while (next_permutation(p.begin(), p.end()));
    return cnt;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{2,2},{0,0}}; ok &= Solution().numberOfPermutations(3, r) == 2; }
    { vector<vector<int>> r{{2,2},{1,1},{0,0}}; ok &= Solution().numberOfPermutations(3, r) == 1; }
    { vector<vector<int>> r{{0,0},{1,0}}; ok &= Solution().numberOfPermutations(2, r) == 1; }
    if (!ok) { cout << "FAIL 3193 examples\n"; return 0; }
    mt19937 rng(97);
    for (int it = 0; it < 300; it++) {
        int n = 2 + rng() % 6; vector<vector<int>> r{{n - 1, (int)(rng() % (n * (n - 1) / 2 + 2))}};
        for (int e = 0; e < n - 1; e++) if (rng() % 3 == 0) r.push_back({e, (int)(rng() % (e * (e + 1) / 2 + 2))});
        shuffle(r.begin(), r.end(), rng);
        if (Solution().numberOfPermutations(n, r) != brute(n, r)) { ok = false; break; }
    }
    cout << (ok ? "OK 3193" : "FAIL 3193 brute") << "\n";
}
