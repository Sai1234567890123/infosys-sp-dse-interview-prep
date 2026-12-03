// LC 1787 Make the XOR of All Segments Equal to Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minChanges(vector<int>& nums, int k) {
        // All windows of size k XOR to 0  <=>  nums[i] == nums[i+k] for all i, and one window XORs to 0.
        // So group j = {positions i with i % k == j} must all equal one value a_j, with a_0^...^a_{k-1} = 0.
        const int M = 1024, INF = 1e9;
        int n = nums.size();
        vector<int> dp(M, INF);              // dp[x] = min changes for groups done so far with XOR x
        dp[0] = 0;
        for (int j = 0; j < k; j++) {
            unordered_map<int, int> freq; int sz = 0;
            for (int i = j; i < n; i += k) { freq[nums[i]]++; sz++; }
            int bestPrev = *min_element(dp.begin(), dp.end());
            // option 1: pick a value not present in the group -> change all sz, any XOR is reachable
            vector<int> nd(M, bestPrev + sz);
            // option 2: pick a value v present in the group -> change sz - freq[v] elements
            for (int x = 0; x < M; x++) {
                if (dp[x] >= INF) continue;
                for (auto& [v, f] : freq) nd[x ^ v] = min(nd[x ^ v], dp[x] + sz - f);
            }
            dp = nd;
        }
        return dp[0];
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {   // try every value tuple a_0..a_{k-1} in [0,8) with XOR 0
    int n = a.size(), best = INT_MAX, tot = 1; for (int j = 0; j < k; j++) tot *= 8;
    for (int code = 0; code < tot; code++) {
        vector<int> v(k); int c = code, x = 0; for (int j = 0; j < k; j++) { v[j] = c % 8; c /= 8; x ^= v[j]; }
        if (x) continue;
        int ch = 0; for (int i = 0; i < n; i++) ch += a[i] != v[i % k];
        best = min(best, ch);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,0,3,0},{3,4,5,2,1,7,3,4,7},{1,2,4,1,2,5,1,2,6}}; vector<int> ks = {1,3,3}, out = {3,3,3};
    for (int i = 0; i < 3; i++) if (Solution().minChanges(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1787 ex" << i + 1 << "\n"; }
    mt19937 rng(31);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % min(n, 4) + 1; vector<int> a(n); for (auto& x : a) x = rng() % 8;
        if (Solution().minChanges(a, k) != brute(a, k)) { ok = false; cout << "FAIL 1787 brute\n"; }
    }
    { vector<int> a(2000); for (auto& x : a) x = rng() % 1024; auto t0 = clock(); Solution().minChanges(a, 1); Solution().minChanges(a, 2000); Solution().minChanges(a, 45);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1.5) { ok = false; cout << "FAIL 1787 slow\n"; } }
    if (ok) cout << "OK 1787\n";
}
