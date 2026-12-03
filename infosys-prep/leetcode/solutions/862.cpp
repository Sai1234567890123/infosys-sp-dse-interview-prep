// LC 862 Shortest Subarray with Sum at Least K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        deque<int> dq;                    // candidate start indices, pre[] increasing front -> back
        int best = INT_MAX;
        for (int j = 0; j <= n; j++) {
            // the front start works for j; any later j would only be longer, so pop it
            while (!dq.empty() && pre[j] - pre[dq.front()] >= k) { best = min(best, j - dq.front()); dq.pop_front(); }
            // a start with a prefix >= pre[j] is never better than j (larger sum ahead AND later)
            while (!dq.empty() && pre[dq.back()] >= pre[j]) dq.pop_back();
            dq.push_back(j);
        }
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1},{1,2},{2,-1,2}}; vector<int> ks = {1,4,3}, out = {1,-1,3};
    for (int i = 0; i < 3; i++) if (Solution().shortestSubarray(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 862 ex" << i + 1 << "\n"; }
    mt19937 rng(16);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10; int k = rng() % 25 + 1;
        int exp = INT_MAX; for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j]; if (s >= k) exp = min(exp, j - i + 1); } }
        if (exp == INT_MAX) exp = -1;
        if (Solution().shortestSubarray(a, k) != exp) { ok = false; cout << "FAIL 862 brute\n"; }
    }
    if (ok) cout << "OK 862\n";
}
