// LC 3171 Find Subarray With Bitwise OR Closest to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {
        // ors = distinct OR values of subarrays ending at the current index.
        // OR only gains bits as the subarray grows left, so there are at most ~31 distinct values.
        vector<int> ors;
        int ans = INT_MAX;
        for (int x : nums) {
            vector<int> next = {x};
            for (int v : ors) {
                int w = v | x;
                if (w != next.back()) next.push_back(w);   // values are non-decreasing, skip duplicates
            }
            for (int w : next) ans = min(ans, abs(k - w));
            ors = next;
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int best = INT_MAX;
    for (size_t l = 0; l < a.size(); l++) { int o = 0; for (size_t r = l; r < a.size(); r++) { o |= a[r]; best = min(best, abs(k - o)); } }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,4,5},{1,3,1,3},{1}}; vector<int> ks = {3,2,10}, out = {0,1,9};
    for (int i = 0; i < 3; i++) if (Solution().minimumDifference(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 3171 ex" << i + 1 << "\n"; }
    mt19937 rng(3171);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 20 + 1; vector<int> a(n); int V = it % 2 ? 64 : 1000000000;
        for (auto& x : a) x = rng() % V + 1;
        int k = rng() % V + 1;
        if (Solution().minimumDifference(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3171 brute\n"; }
    }
    if (ok) cout << "OK 3171\n";
}
