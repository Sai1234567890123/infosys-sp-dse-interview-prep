// LC 689 Maximum Sum of 3 Non-Overlapping Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
        int n = nums.size(), m = n - k + 1;
        vector<long long> w(m);                      // w[i] = sum of nums[i..i+k-1]
        long long s = 0;
        for (int i = 0; i < n; i++) {
            s += nums[i];
            if (i >= k) s -= nums[i - k];
            if (i >= k - 1) w[i - k + 1] = s;
        }
        vector<int> left(m), right(m);               // index of best window in w[0..i] / w[i..m-1]
        for (int i = 0, best = 0; i < m; i++) {
            if (w[i] > w[best]) best = i;            // strict > keeps the earliest index (lexicographic)
            left[i] = best;
        }
        for (int i = m - 1, best = m - 1; i >= 0; i--) {
            if (w[i] >= w[best]) best = i;           // >= prefers the earlier index on ties
            right[i] = best;
        }
        vector<int> ans;
        long long top = -1;
        for (int mid = k; mid + k < m; mid++) {        // middle window start; leaves room left and right
            int a = left[mid - k], c = right[mid + k];
            long long tot = w[a] + w[mid] + w[c];
            if (tot > top) { top = tot; ans = {a, mid, c}; }               // strict > keeps the earliest answer
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a, int k) {
    int n = a.size(); long long best = -1; vector<int> r;
    auto sum = [&](int i) { long long s = 0; for (int j = i; j < i + k; j++) s += a[j]; return s; };
    for (int i = 0; i + k <= n; i++) for (int j = i + k; j + k <= n; j++) for (int l = j + k; l + k <= n; l++) {
        long long s = sum(i) + sum(j) + sum(l); if (s > best) { best = s; r = {i, j, l}; } }
    return r;
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,1,2,6,7,5,1}, b = {1,2,1,2,1,2,1,2,1};
    if (Solution().maxSumOfThreeSubarrays(a, 2) != vector<int>{0,3,5}) { ok = false; cout << "FAIL 689 ex1\n"; }
    if (Solution().maxSumOfThreeSubarrays(b, 2) != vector<int>{0,2,4}) { ok = false; cout << "FAIL 689 ex2\n"; }
    mt19937 rng(32);
    for (int t = 0; t < 500 && ok; t++) {
        int k = rng() % 3 + 1, n = 3 * k + rng() % 6; vector<int> v(n); for (auto& x : v) x = rng() % 4 + 1;
        if (Solution().maxSumOfThreeSubarrays(v, k) != brute(v, k)) { ok = false; cout << "FAIL 689 brute\n"; }
    }
    if (ok) cout << "OK 689\n";
}
