// LC 3351 Sum of Good Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfGoodSubsequences(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        const int V = 100002;
        // cnt[v] = number of good subsequences (so far) ending with value v, sum[v] = total of their sums
        vector<long long> cnt(V + 1, 0), sum(V + 1, 0);
        for (int x : nums) {
            long long c = 1, s = x;                        // x alone
            for (int y : {x - 1, x + 1}) {                 // append x to sequences ending in x-1 or x+1
                if (y < 0) continue;
                c = (c + cnt[y]) % MOD;
                s = (s + sum[y] + cnt[y] * x) % MOD;       // each of those cnt[y] sequences gains x
            }
            cnt[x] = (cnt[x] + c) % MOD;
            sum[x] = (sum[x] + s) % MOD;
        }
        long long ans = 0;
        for (long long v : sum) ans = (ans + v) % MOD;
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long t = 0;
    for (int m = 1; m < (1 << n); m++) {
        vector<int> v; for (int i = 0; i < n; i++) if (m >> i & 1) v.push_back(a[i]);
        bool good = true; for (size_t i = 1; i < v.size(); i++) if (abs(v[i] - v[i - 1]) != 1) good = false;
        if (good) for (int x : v) t += x;
    }
    return t % 1000000007LL;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, long long exp) { int r = Solution().sumOfGoodSubsequences(a); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,1}, 14);
    chk({3,4,5}, 40);
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 5;
        chk(a, brute(a));
    }
    { vector<int> a(100000); for (int i = 0; i < 100000; i++) a[i] = (i % 2) ? 100000 : 99999; Solution().sumOfGoodSubsequences(a); }
    cout << (ok ? "OK 3351" : "FAIL 3351") << "\n";
}
