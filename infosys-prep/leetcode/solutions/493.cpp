// LC 493 Reverse Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
    long long cnt = 0;
    void solve(vector<int>& a, vector<int>& tmp, int l, int r) {   // sorts a[l..r)
        if (r - l <= 1) return;
        int m = (l + r) / 2;
        solve(a, tmp, l, m); solve(a, tmp, m, r);
        int j = m;
        for (int i = l; i < m; i++) {           // both halves sorted: j only moves forward
            while (j < r && (long long)a[i] > 2LL * a[j]) j++;
            cnt += j - m;
        }
        merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, tmp.begin() + l);
        copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    }
public:
    int reversePairs(vector<int>& nums) {
        vector<int> tmp(nums.size());
        cnt = 0;
        solve(nums, tmp, 0, nums.size());
        return (int)cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,3,1}; ok &= Solution().reversePairs(a) == 2; }
    { vector<int> a{2,4,3,5,1}; ok &= Solution().reversePairs(a) == 3; }
    { vector<int> a{INT_MAX, INT_MAX, INT_MIN}; ok &= Solution().reversePairs(a) == 2; }
    mt19937 rng(493);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int e = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) e += (long long)a[i] > 2LL * a[j];
        if (Solution().reversePairs(a) != e) { ok = false; cout << "FAIL 493 brute\n"; }
    }
    cout << (ok ? "OK 493" : "FAIL 493") << "\n";
}
