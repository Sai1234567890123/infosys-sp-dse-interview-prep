// LC 1838 Frequency of the Most Frequent Element
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        long long sum = 0;                  // sum of the window nums[l..r]
        int l = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            sum += nums[r];
            // cost to raise every element of the window to nums[r]
            while ((long long)nums[r] * (r - l + 1) - sum > k) sum -= nums[l++];
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    sort(a.begin(), a.end()); int n = a.size(), best = 0;
    for (int j = 0; j < n; j++) {          // target a[j]; raise the closest smaller values first
        long long cost = 0;
        for (int c = 0; j - c >= 0; c++) { cost += a[j] - a[j - c]; if (cost <= k) best = max(best, c + 1); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,4}; ok &= Solution().maxFrequency(a, 5) == 3; }
    { vector<int> a{1,4,8,13}; ok &= Solution().maxFrequency(a, 5) == 2; }
    { vector<int> a{3,9,6}; ok &= Solution().maxFrequency(a, 2) == 1; }
    if (!ok) cout << "FAIL 1838 example\n";
    mt19937 rng(5);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, k = 1 + rng() % 15; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 12;
        auto c = a;
        if (Solution().maxFrequency(c, k) != brute(a, k)) { ok = false; cout << "FAIL 1838 brute\n"; }
    }
    if (ok) cout << "OK 1838\n";
}
