// LC 992 Subarrays with K Different Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of subarrays with AT MOST k distinct values
    int atMost(const vector<int>& a, int k) {
        vector<int> cnt(a.size() + 1, 0);       // values are in [1, n]
        int l = 0, distinct = 0, res = 0;
        for (int r = 0; r < (int)a.size(); r++) {
            if (cnt[a[r]]++ == 0) distinct++;
            while (distinct > k)                 // shrink until window is valid again
                if (--cnt[a[l++]] == 0) distinct--;
            res += r - l + 1;                    // all subarrays ending at r starting in [l, r]
        }
        return res;
    }
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);   // exactly k
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) { set<int> s; for (int j = i; j < n; j++) { s.insert(a[j]); c += (int)s.size() == k; } }
    return c;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int>> tests = {{{1,2,1,2,3}, 2, 7}, {{1,2,1,3,4}, 3, 3}};
    for (auto& [a, k, exp] : tests) {
        int got = Solution().subarraysWithKDistinct(a, k);
        if (got != exp) { ok = false; cout << "FAIL 992 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(992);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % min(n, 4) + 1;
        int k = rng() % n + 1;
        int g = Solution().subarraysWithKDistinct(a, k), b = brute(a, k);
        if (g != b) { ok = false; cout << "FAIL 992 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 992\n";
}
