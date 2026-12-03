// LC 2518 Number of Great Partitions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPartitions(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        long long total = 0;
        for (int x : nums) total += x;
        if (total < 2LL * k) return 0;                 // both groups cannot reach k
        // cnt[s] = number of subsets with sum s, only for s < k (the "bad" groups)
        vector<long long> cnt(k, 0);
        cnt[0] = 1;
        long long all = 1;
        for (int x : nums) {
            all = all * 2 % MOD;
            for (int s = k - 1; s >= x; s--) cnt[s] = (cnt[s] + cnt[s - x]) % MOD;
        }
        long long bad = 0;
        for (int s = 0; s < k; s++) bad = (bad + cnt[s]) % MOD;
        // since total >= 2k, a group with sum < k forces the other to be >= k: no double counting
        return ((all - 2 * bad) % MOD + MOD) % MOD;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), c = 0; long long tot = accumulate(a.begin(), a.end(), 0LL);
    for (int m = 0; m < (1 << n); m++) { long long s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; if (s >= k && tot - s >= k) c++; }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int e) { if (Solution().countPartitions(a, k) != e) ok = false, cout << "FAIL 2518 ex\n"; };
    chk({1,2,3,4}, 4, 6); chk({3,3,3}, 4, 0); chk({6,6}, 2, 2);
    mt19937 rng(22);
    for (int t = 0; t < 300; t++) {
        int n = rng()%10+1, k = rng()%15+1; vector<int> a(n); for (auto& x : a) x = rng()%8+1;
        if (Solution().countPartitions(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2518 brute\n"; break; }
    }
    if (ok) cout << "OK 2518\n";
}
