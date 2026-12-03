// LC 480 Sliding Window Median
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        // lo holds the smaller half (size (k+1)/2), hi the larger half; multisets allow deleting any value
        multiset<int> lo, hi;
        auto rebalance = [&]() {
            while (lo.size() > hi.size() + 1) { hi.insert(*prev(lo.end())); lo.erase(prev(lo.end())); }
            while (lo.size() < hi.size())     { lo.insert(*hi.begin());     hi.erase(hi.begin()); }
        };
        vector<double> res;
        for (int i = 0; i < (int)nums.size(); i++) {
            if (lo.empty() || nums[i] <= *prev(lo.end())) lo.insert(nums[i]); else hi.insert(nums[i]);
            if (i >= k) {                                   // remove the element leaving the window
                int out = nums[i - k];
                auto it = lo.find(out);
                if (it != lo.end()) lo.erase(it); else hi.erase(hi.find(out));
            }
            rebalance();
            if (i >= k - 1) {
                if (k % 2) res.push_back(*prev(lo.end()));
                else res.push_back(((double)*prev(lo.end()) + *hi.begin()) / 2.0);  // double avoids int overflow
            }
        }
        return res;
    }
};
// ---- tests ----
vector<double> brute(const vector<int>& a, int k) {
    vector<double> r;
    for (int i = 0; i + k <= (int)a.size(); i++) { vector<long long> w(a.begin() + i, a.begin() + i + k); sort(w.begin(), w.end()); r.push_back(k % 2 ? (double)w[k / 2] : (w[k / 2 - 1] + w[k / 2]) / 2.0); }
    return r;
}
bool near(const vector<double>& a, const vector<double>& b) { if (a.size() != b.size()) return false; for (size_t i = 0; i < a.size(); i++) if (fabs(a[i] - b[i]) > 1e-5) return false; return true; }
int main() {
    bool ok = true;
    { vector<int> a{1,3,-1,-3,5,3,6,7}; ok &= near(Solution().medianSlidingWindow(a, 3), {1,-1,-1,3,5,6}); }
    { vector<int> a{1,2,3,4,2,3,1,4,2}; ok &= near(Solution().medianSlidingWindow(a, 3), {2,3,3,3,2,3,2}); }
    { vector<int> a{INT_MAX, INT_MAX}; ok &= near(Solution().medianSlidingWindow(a, 2), {2147483647.0}); }
    mt19937 rng(109);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % n; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        if (!near(Solution().medianSlidingWindow(a, k), brute(a, k))) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 480" : "FAIL 480") << "\n";
}
