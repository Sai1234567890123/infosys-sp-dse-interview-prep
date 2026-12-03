// LC 3107 Minimum Operations to Make Median of Array Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minOperationsToMakeMedianK(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), m = n / 2;          // median = larger middle = nums[n/2]
        long long ops = 0;
        if (nums[m] > k) {
            // lower the median to k; everything left of it that is above k must come down too
            for (int i = m; i >= 0 && nums[i] > k; i--) ops += nums[i] - k;
        } else {
            // raise the median to k; everything right of it that is below k must go up too
            for (int i = m; i < n && nums[i] < k; i++) ops += k - nums[i];
        }
        return ops;
    }
};
// ---- tests ----
long long best;
void rec(vector<int>& a, vector<int>& b, int i, long long cost, int k) { // try every final array with values 0..5
    if (cost >= best) return;
    if (i == (int)a.size()) { vector<int> s = b; sort(s.begin(), s.end()); if (s[s.size() / 2] == k) best = cost; return; }
    for (int v = 0; v <= 5; v++) { b[i] = v; rec(a, b, i + 1, cost + abs(v - a[i]), k); }
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{2,5,6,8,5},{2,5,6,8,5},{1,2,3,4,5,6}}; vector<int> ks = {4,7,4}; vector<long long> out = {2,3,0};
    for (int i = 0; i < 3; i++) if (Solution().minOperationsToMakeMedianK(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 3107 ex" << i + 1 << "\n"; }
    mt19937 rng(33);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 5 + 1, k = rng() % 4 + 1; vector<int> a(n), b(n); for (auto& x : a) x = rng() % 5;
        best = LLONG_MAX; rec(a, b, 0, 0, k); vector<int> c = a;
        if (Solution().minOperationsToMakeMedianK(c, k) != best) { ok = false; cout << "FAIL 3107 brute\n"; }
    }
    if (ok) cout << "OK 3107\n";
}
