// LC 164 Maximum Gap
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) return 0;
        int lo = *min_element(nums.begin(), nums.end()), hi = *max_element(nums.begin(), nums.end());
        if (lo == hi) return 0;
        // pigeonhole: the max gap is at least ceil((hi-lo)/(n-1)), so with buckets of that width
        // the answer is never inside a bucket, only between neighbouring non-empty buckets
        int width = max(1, (hi - lo) / (n - 1));
        int cnt = (hi - lo) / width + 1;
        vector<int> bmin(cnt, INT_MAX), bmax(cnt, INT_MIN);
        for (int x : nums) {
            int b = (x - lo) / width;
            bmin[b] = min(bmin[b], x);
            bmax[b] = max(bmax[b], x);
        }
        int best = 0, prevMax = lo;
        for (int b = 0; b < cnt; b++) {
            if (bmin[b] == INT_MAX) continue;      // empty bucket
            best = max(best, bmin[b] - prevMax);   // gap from previous non-empty bucket
            prevMax = bmax[b];
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,6,9,1},{10}}; vector<int> out = {3,0};
    for (int i = 0; i < 2; i++) if (Solution().maximumGap(in[i]) != out[i]) { ok = false; cout << "FAIL 164 ex" << i + 1 << "\n"; }
    mt19937 rng(34);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> a(n); int R = rng() % 2 ? 20 : 1000000000; for (auto& x : a) x = rng() % R;
        vector<int> s = a; sort(s.begin(), s.end()); int e = 0; for (int i = 1; i < n; i++) e = max(e, s[i] - s[i - 1]);
        if (Solution().maximumGap(a) != e) { ok = false; cout << "FAIL 164 brute\n"; }
    }
    if (ok) cout << "OK 164\n";
}
