// LC 3134 Find the Median of the Uniqueness Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of subarrays with at most x distinct values (sliding window)
    long long atMost(const vector<int>& a, int x) {
        vector<int> cnt(100001, 0);
        long long res = 0; int distinct = 0, l = 0;
        for (int r = 0; r < (int)a.size(); r++) {
            if (cnt[a[r]]++ == 0) distinct++;
            while (distinct > x) if (--cnt[a[l++]] == 0) distinct--;
            res += r - l + 1;                     // all subarrays ending at r that start in [l, r]
        }
        return res;
    }
public:
    int medianOfUniquenessArray(vector<int>& nums) {
        long long n = nums.size(), total = n * (n + 1) / 2;
        long long need = (total + 1) / 2;         // median = the need-th smallest value (lower middle)
        int lo = 1, hi = n;
        while (lo < hi) {                         // smallest x with atMost(x) >= need
            int mid = (lo + hi) / 2;
            if (atMost(nums, mid) >= need) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    vector<int> u; int n = a.size();
    for (int i = 0; i < n; i++) { set<int> s; for (int j = i; j < n; j++) { s.insert(a[j]); u.push_back(s.size()); } }
    sort(u.begin(), u.end()); return u[(u.size() - 1) / 2];
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().medianOfUniquenessArray(a) == 1; }
    { vector<int> a{3,4,3,4,5}; ok &= Solution().medianOfUniquenessArray(a) == 2; }
    { vector<int> a{4,3,5,4}; ok &= Solution().medianOfUniquenessArray(a) == 2; }
    if (!ok) { cout << "FAIL 3134 examples\n"; return 0; }
    mt19937 rng(17);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 6;
        if (Solution().medianOfUniquenessArray(a) != brute(a)) { cout << "FAIL 3134 brute\n"; return 0; }
    }
    cout << "OK 3134\n";
}
