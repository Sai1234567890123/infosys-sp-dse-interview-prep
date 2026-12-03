// LC 3082 Find the Sum of the Power of All Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfPower(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        // Count pairs (S subset of T subset of nums) with sum(S) == k.
        // Each element: in S (adds to sum), or in T only, or outside T (2 ways that keep the sum).
        vector<long long> f(k + 1, 0);
        f[0] = 1;
        for (int x : nums) {
            for (int s = k; s >= 0; s--) {
                long long v = 2 * f[s];                 // element not in S: 2 choices
                if (s >= x) v += f[s - x];              // element in S
                f[s] = v % MOD;
            }
        }
        return f[k];
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    int n = a.size(); long long tot = 0;
    for (int T = 0; T < (1 << n); T++)
        for (int S = T;; S = (S - 1) & T) {
            int s = 0; for (int i = 0; i < n; i++) if (S >> i & 1) s += a[i];
            if (s == k) tot++;
            if (S == 0) break;
        }
    return tot;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int e) { if (Solution().sumOfPower(a, k) != e) ok = false, cout << "FAIL 3082 ex\n"; };
    chk({1,2,3},3,6); chk({2,3,3},5,4); chk({1,2,3},7,0);
    mt19937 rng(2);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 9 + 1, k = rng() % 12 + 1; vector<int> a(n);
        for (auto& x : a) x = rng() % 6 + 1;
        if (Solution().sumOfPower(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3082 brute\n"; break; }
    }
    if (ok) cout << "OK 3082\n";
}
