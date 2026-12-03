// LC 3013 Divide an Array Into Subarrays With Minimum Cost II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(vector<int>& nums, int k, int dist) {
        // pick k-1 start indices from [1, n-1] that all fit in a window of dist+1 indices;
        // for each window, the best choice is its k-1 smallest values
        int n = nums.size(), need = k - 1;
        multiset<int> L, R;                 // L = the need smallest of the window, R = the rest
        long long sumL = 0, best = LLONG_MAX;
        auto balance = [&]() {
            while ((int)L.size() > need) { auto it = prev(L.end()); sumL -= *it; R.insert(*it); L.erase(it); }
            while ((int)L.size() < need && !R.empty()) { auto it = R.begin(); sumL += *it; L.insert(*it); R.erase(it); }
            // keep every value in L <= every value in R
            while (!L.empty() && !R.empty() && *prev(L.end()) > *R.begin()) {
                int a = *prev(L.end()), b = *R.begin();
                L.erase(prev(L.end())); R.erase(R.begin());
                L.insert(b); R.insert(a); sumL += b - a;
            }
        };
        auto add = [&](int v) { L.insert(v); sumL += v; balance(); };
        auto rem = [&](int v) {
            auto it = L.find(v);
            if (it != L.end()) { L.erase(it); sumL -= v; }   // equal copies are interchangeable
            else R.erase(R.find(v));
            balance();
        };
        for (int i = 1; i <= 1 + dist; i++) add(nums[i]);      // first window [1, 1+dist]
        best = sumL;
        for (int l = 2; l + dist <= n - 1; l++) {              // slide the window one step right
            rem(nums[l - 1]); add(nums[l + dist]);
            best = min(best, sumL);
        }
        return nums[0] + best;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k, int dist) {   // try every choice of k-1 cut positions
    int n = a.size(); long long best = LLONG_MAX;
    for (int m = 0; m < (1 << (n - 1)); m++) {
        if (__builtin_popcount(m) != k - 1) continue;
        int lo = -1, hi = -1; long long s = a[0];
        for (int i = 0; i < n - 1; i++) if (m >> i & 1) { int idx = i + 1; if (lo < 0) lo = idx; hi = idx; s += a[idx]; }
        if (hi - lo <= dist) best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,6,4,2}; ok &= Solution().minimumCost(a, 3, 3) == 5; }
    { vector<int> a{10,1,2,2,2,1}; ok &= Solution().minimumCost(a, 4, 3) == 15; }
    { vector<int> a{10,8,18,9}; ok &= Solution().minimumCost(a, 3, 1) == 36; }
    if (!ok) { cout << "FAIL 3013 examples\n"; return 0; }
    mt19937 rng(19);
    for (int it = 0; it < 500; it++) {
        int n = 3 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 10;
        int k = 3 + rng() % (n - 2); int dist = (k - 2) + rng() % (n - 2 - (k - 2) + 1);
        if (Solution().minimumCost(a, k, dist) != brute(a, k, dist)) { cout << "FAIL 3013 brute\n"; return 0; }
    }
    cout << "OK 3013\n";
}
