// LC 2597 The Number of Beautiful Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int beautifulSubsets(vector<int>& nums, int k) {
        // only values in the same residue class mod k can conflict; inside a class only neighbours v, v+k
        map<int, map<int, int>> groups;                  // residue -> (value -> count)
        for (int x : nums) groups[x % k][x]++;
        long long total = 1;
        for (auto& [r, cnt] : groups) {
            // house-robber over sorted values: take (any non-empty choice of copies) or skip
            long long skip = 1, take = 0;                // ways where last value is skipped / taken
            int prev = INT_MIN;
            for (auto [v, c] : cnt) {
                long long ways = (1LL << c) - 1;         // non-empty subsets of the c copies
                long long ns = skip + take;
                long long nt = (v - prev == k ? skip : skip + take) * ways;  // conflict with prev only if taken
                skip = ns; take = nt; prev = v;
            }
            total *= skip + take;                        // classes are independent
        }
        return total - 1;                                // drop the empty subset
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), cnt = 0;
    for (int m = 1; m < (1 << n); m++) { bool good = true;
        for (int i = 0; i < n && good; i++) for (int j = 0; j < n; j++) if ((m >> i & 1) && (m >> j & 1) && a[i] - a[j] == k) { good = false; break; }
        cnt += good; }
    return cnt;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {2,4,6}, b = {1};
    ok &= s.beautifulSubsets(a, 2) == 4; ok &= s.beautifulSubsets(b, 1) == 1;
    mt19937 rng(16);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 12 + 1, k = rng() % 4 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 10 + 1;
        if (s.beautifulSubsets(v, k) != brute(v, k)) ok = false;
    }
    cout << (ok ? "OK 2597" : "FAIL 2597") << endl;
}
