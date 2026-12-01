// LC 1031 Maximum Sum of Two Non-Overlapping Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // best sum when a window of length a comes before a window of length b
    int solve(const vector<int>& pre, int a, int b) {
        int n = pre.size() - 1, bestA = 0, res = 0;
        for (int i = a + b; i <= n; i++) {
            bestA = max(bestA, pre[i - b] - pre[i - b - a]);   // best a-window ending at or before i-b
            res = max(res, bestA + pre[i] - pre[i - b]);       // b-window is nums[i-b .. i-1]
        }
        return res;
    }
public:
    int maxSumTwoNoOverlap(vector<int>& nums, int firstLen, int secondLen) {
        int n = nums.size();
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        return max(solve(pre, firstLen, secondLen), solve(pre, secondLen, firstLen));  // either order
    }
};
// ---- tests ----
int brute(vector<int>& a, int L, int M) {
    int n = a.size(), best = 0;
    for (int i = 0; i + L <= n; i++) for (int j = 0; j + M <= n; j++) if (i + L <= j || j + M <= i) {
        int s = 0; for (int x = i; x < i + L; x++) s += a[x]; for (int x = j; x < j + M; x++) s += a[x]; best = max(best, s); }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{0,6,5,2,2,5,1,9,4},{3,8,1,3,2,1,8,9,0},{2,1,5,6,0,9,5,0,3,8}};
    vector<int> f = {1,3,4}, s = {2,2,3}, out = {20,29,31};
    for (int i = 0; i < 3; i++) if (Solution().maxSumTwoNoOverlap(in[i], f[i], s[i]) != out[i]) { ok = false; cout << "FAIL 1031 ex" << i + 1 << "\n"; }
    mt19937 rng(18);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 2, L = rng() % (n - 1) + 1, M = rng() % (n - L) + 1; vector<int> a(n); for (auto& x : a) x = rng() % 10;
        if (Solution().maxSumTwoNoOverlap(a, L, M) != brute(a, L, M)) { ok = false; cout << "FAIL 1031 brute\n"; }
    }
    if (ok) cout << "OK 1031\n";
}
