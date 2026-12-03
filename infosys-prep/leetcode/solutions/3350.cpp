// LC 3350 Adjacent Increasing Subarrays Detection II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxIncreasingSubarrays(vector<int>& nums) {
        int n = nums.size(), ans = 0, prevRun = 0, run = 1;
        for (int i = 1; i <= n; i++) {
            if (i < n && nums[i] > nums[i - 1]) { run++; continue; }
            // a maximal strictly increasing run of length 'run' ends at i-1
            ans = max(ans, run / 2);               // split one run into two halves
            ans = max(ans, min(prevRun, run));     // tail of the previous run + head of this one
            prevRun = run; run = 1;
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 0;
    auto inc = [&](int s, int k) { for (int i = s + 1; i < s + k; i++) if (a[i] <= a[i - 1]) return false; return true; };
    for (int k = 1; 2 * k <= n; k++) for (int s = 0; s + 2 * k <= n; s++) if (inc(s, k) && inc(s + k, k)) best = k;
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,5,7,8,9,2,3,4,3,1}; if (Solution().maxIncreasingSubarrays(a) != 3) ok = false; }
    { vector<int> a{1,2,3,4,4,4,4,5,6,7}; if (Solution().maxIncreasingSubarrays(a) != 2) ok = false; }
    mt19937 rng(103);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 14; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 7) - 3;
        if (brute(a) != Solution().maxIncreasingSubarrays(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3350" : "FAIL 3350") << "\n";
}
