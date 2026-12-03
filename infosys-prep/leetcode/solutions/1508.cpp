// LC 1508 Range Sum of Sorted Subarray Sums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rangeSum(vector<int>& nums, int n, int left, int right) {
        const int MOD = 1e9 + 7;
        vector<int> sums;                         // n(n+1)/2 <= 500500 values, each <= 100000
        sums.reserve(n * (n + 1) / 2);
        for (int i = 0; i < n; i++) {
            int s = 0;
            for (int j = i; j < n; j++) { s += nums[j]; sums.push_back(s); }   // running sum of nums[i..j]
        }
        sort(sums.begin(), sums.end());
        long long ans = 0;
        for (int k = left - 1; k < right; k++) ans = (ans + sums[k]) % MOD;   // 1-indexed range
        return (int)ans;
    }
};
// ---- tests ----
// independent check: k-way merge of the n sorted rows "sums starting at i" with a min-heap
int heapWay(vector<int> a, int left, int right) {
    int n = a.size(); long long ans = 0;
    priority_queue<tuple<long long,int,int>, vector<tuple<long long,int,int>>, greater<>> q;   // (sum, start, end)
    for (int i = 0; i < n; i++) q.push({a[i], i, i});
    for (int k = 1; k <= right; k++) {
        auto [s, i, j] = q.top(); q.pop();
        if (k >= left) ans = (ans + s) % 1000000007;
        if (j + 1 < n) q.push({s + a[j + 1], i, j + 1});
    }
    return (int)ans;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4}; ok &= Solution().rangeSum(a, 4, 1, 5) == 13; }
    { vector<int> a{1,2,3,4}; ok &= Solution().rangeSum(a, 4, 3, 4) == 6; }
    { vector<int> a{1,2,3,4}; ok &= Solution().rangeSum(a, 4, 1, 10) == 50; }
    mt19937 rng(1508);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 30; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 100;
        int tot = n * (n + 1) / 2, l = 1 + rng() % tot, r = l + rng() % (tot - l + 1);
        if (Solution().rangeSum(a, n, l, r) != heapWay(a, l, r)) { ok = false; cout << "FAIL 1508 brute\n"; }
    }
    { vector<int> a(1000, 100); ok &= Solution().rangeSum(a, 1000, 1, 500500) == heapWay(a, 1, 500500); }
    cout << (ok ? "OK 1508" : "FAIL 1508") << "\n";
}
