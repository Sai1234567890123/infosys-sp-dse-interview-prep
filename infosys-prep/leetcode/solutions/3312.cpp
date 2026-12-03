// LC 3312 Sorted GCD Pair Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> gcdValues(vector<int>& nums, vector<long long>& queries) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<long long> freq(mx + 1, 0), exact(mx + 1, 0);
        for (int x : nums) freq[x]++;
        for (int d = mx; d >= 1; d--) {
            long long c = 0;                       // how many numbers are divisible by d
            for (int k = d; k <= mx; k += d) c += freq[k];
            exact[d] = c * (c - 1) / 2;            // pairs whose gcd is a multiple of d
            for (int k = 2 * d; k <= mx; k += d) exact[d] -= exact[k];   // keep only gcd exactly d
        }
        vector<long long> pre(mx + 1, 0);          // pre[g] = number of pairs with gcd <= g
        for (int g = 1; g <= mx; g++) pre[g] = pre[g - 1] + exact[g];
        vector<int> ans;
        for (long long q : queries)                // index q lies in the first g with pre[g] > q
            ans.push_back(upper_bound(pre.begin(), pre.end(), q) - pre.begin());
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,3,4}; vector<long long> q{0,2,2}; if (Solution().gcdValues(a, q) != vector<int>{1,2,2}) ok = false; }
    { vector<int> a{4,4,2,1}; vector<long long> q{5,3,1,0}; if (Solution().gcdValues(a, q) != vector<int>{4,2,1,1}) ok = false; }
    { vector<int> a{2,2}; vector<long long> q{0,0}; if (Solution().gcdValues(a, q) != vector<int>{2,2}) ok = false; }
    mt19937 rng(89);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        vector<int> g; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) g.push_back(__gcd(a[i], a[j]));
        sort(g.begin(), g.end());
        vector<long long> q; vector<int> e; for (int t = 0; t < 10; t++) { int idx = rng() % g.size(); q.push_back(idx); e.push_back(g[idx]); }
        if (Solution().gcdValues(a, q) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3312" : "FAIL 3312") << "\n";
}
