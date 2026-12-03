// LC 2741 Special Permutations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int specialPerm(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size(), N = 1 << n;
        // dp[mask][last] = orderings of the set mask ending with index last, every adjacent pair dividing
        vector<vector<long long>> dp(N, vector<long long>(n, 0));
        for (int i = 0; i < n; i++) dp[1 << i][i] = 1;
        for (int mask = 1; mask < N; mask++)
            for (int last = 0; last < n; last++) {
                if (!dp[mask][last]) continue;
                for (int nx = 0; nx < n; nx++) {
                    if (mask >> nx & 1) continue;
                    if (nums[nx] % nums[last] && nums[last] % nums[nx]) continue;  // neither divides the other
                    dp[mask | 1 << nx][nx] = (dp[mask | 1 << nx][nx] + dp[mask][last]) % MOD;
                }
            }
        long long ans = 0;
        for (int i = 0; i < n; i++) ans = (ans + dp[N - 1][i]) % MOD;
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    sort(a.begin(), a.end()); long long c = 0;
    do {
        bool g = true;
        for (size_t i = 0; i + 1 < a.size(); i++) if (a[i] % a[i + 1] && a[i + 1] % a[i]) g = false;
        c += g;
    } while (next_permutation(a.begin(), a.end()));
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {2,3,6}, b = {1,4,3};
    if (Solution().specialPerm(a) != 2) { ok = false; cout << "FAIL 2741 ex1\n"; }
    if (Solution().specialPerm(b) != 2) { ok = false; cout << "FAIL 2741 ex2\n"; }
    mt19937 rng(23);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 2; set<int> s; while ((int)s.size() < n) s.insert(rng() % 24 + 1);
        vector<int> v(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng);
        if (brute(v) != Solution().specialPerm(v)) { ok = false; cout << "FAIL 2741 brute\n"; }
    }
    if (ok) cout << "OK 2741\n";
}
