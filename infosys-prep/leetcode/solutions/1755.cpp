// LC 1755 Closest Subsequence Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // all subset sums of a[l..r)
    vector<int> sums(const vector<int>& a, int l, int r) {
        vector<int> s{0};
        for (int i = l; i < r; i++) {
            int sz = s.size();
            for (int j = 0; j < sz; j++) s.push_back(s[j] + a[i]);   // add a[i] to every old sum
        }
        return s;
    }
public:
    int minAbsDifference(vector<int>& nums, int goal) {
        int n = nums.size(), h = n / 2;
        vector<int> L = sums(nums, 0, h), R = sums(nums, h, n);   // at most 2^20 each
        sort(R.begin(), R.end());
        long long best = LLONG_MAX;
        for (int x : L) {
            long long need = (long long)goal - x;               // want R value closest to need
            auto it = lower_bound(R.begin(), R.end(), need);
            if (it != R.end()) best = min(best, llabs(x + (long long)*it - goal));
            if (it != R.begin()) best = min(best, llabs(x + (long long)*prev(it) - goal));
            if (best == 0) break;
        }
        return (int)best;
    }
};
// ---- tests ----
int brute(vector<int> a, int g) {
    int n = a.size(); long long best = LLONG_MAX;
    for (int m = 0; m < (1 << n); m++) { long long s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; best = min(best, llabs(s - g)); }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{5,-7,3,5}; ok &= Solution().minAbsDifference(a, 6) == 0; }
    { vector<int> a{7,-9,15,-2}; ok &= Solution().minAbsDifference(a, -5) == 1; }
    { vector<int> a{1,2,3}; ok &= Solution().minAbsDifference(a, -7) == 7; }
    if (!ok) { cout << "FAIL 1755 examples\n"; return 0; }
    mt19937 rng(7);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 201) - 100;
        int g = (int)(rng() % 801) - 400;
        vector<int> b = a;
        if (Solution().minAbsDifference(b, g) != brute(a, g)) { cout << "FAIL 1755 brute\n"; return 0; }
    }
    cout << "OK 1755\n";
}
