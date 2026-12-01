// LC 1658 Minimum Operations to Reduce X to Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        // removing from both ends = keeping one middle window whose sum is total - x; make it as long as possible
        long long target = accumulate(nums.begin(), nums.end(), 0LL) - x;
        if (target < 0) return -1;
        int n = nums.size(), best = -1, l = 0;
        long long sum = 0;
        for (int r = 0; r < n; r++) {               // all values positive, so a sliding window works
            sum += nums[r];
            while (sum > target) sum -= nums[l++];
            if (sum == target) best = max(best, r - l + 1);
        }
        return best < 0 ? -1 : n - best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int x) {
    int n = a.size(), best = -1;
    for (int L = 0; L <= n; L++) for (int R = 0; L + R <= n; R++) { long long s = 0;
        for (int i = 0; i < L; i++) s += a[i];
        for (int i = 0; i < R; i++) s += a[n - 1 - i];
        if (s == x && (best < 0 || L + R < best)) best = L + R; }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,1,4,2,3},{5,6,7,8,9},{3,2,20,1,1,3}}; vector<int> xs = {5,4,10}, out = {2,-1,5};
    for (int i = 0; i < 3; i++) if (Solution().minOperations(in[i], xs[i]) != out[i]) { ok = false; cout << "FAIL 1658 ex" << i + 1 << "\n"; }
    mt19937 rng(15);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 5 + 1; int x = rng() % 25 + 1;
        if (Solution().minOperations(a, x) != brute(a, x)) { ok = false; cout << "FAIL 1658 brute\n"; }
    }
    if (ok) cout << "OK 1658\n";
}
