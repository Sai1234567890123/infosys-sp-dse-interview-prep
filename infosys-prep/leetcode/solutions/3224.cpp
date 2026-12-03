// LC 3224 Minimum Array Changes to Make Differences Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minChanges(vector<int>& nums, int k) {
        int n = nums.size();
        // diff[X] after prefix sum = total changes needed if the common difference is X
        vector<int> diff(k + 2, 0);
        for (int i = 0; i < n / 2; i++) {
            int a = min(nums[i], nums[n - 1 - i]), b = max(nums[i], nums[n - 1 - i]);
            int d = b - a;                    // X = d costs 0
            int reach = max(b, k - a);        // with one change, any X in [0, reach] is possible
            // cost 1 on [0, reach], but 0 at X = d, and 2 on (reach, k]
            diff[0] += 1; diff[d] -= 1; diff[d + 1] += 1;
            diff[reach + 1] += 1;             // from reach+1 cost becomes 2
        }
        int best = INT_MAX, cur = 0;
        for (int X = 0; X <= k; X++) { cur += diff[X]; best = min(best, cur); }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int X = 0; X <= k; X++) { int c = 0;
        for (int i = 0; i < n / 2; i++) { int p = a[i], q = a[n - 1 - i];
            if (abs(p - q) == X) continue;
            bool one = false; for (int v = 0; v <= k; v++) if (abs(v - q) == X || abs(p - v) == X) one = true;
            c += one ? 1 : 2; }
        best = min(best, c); }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {1,0,1,2,4,3}, b = {0,1,2,3,3,6,5,4};
    if (Solution().minChanges(a, 4) != 2) { ok = false; cout << "FAIL 3224 ex1\n"; }
    if (Solution().minChanges(b, 6) != 2) { ok = false; cout << "FAIL 3224 ex2\n"; }
    mt19937 rng(21);
    for (int t = 0; t < 400; t++) {
        int n = (rng() % 4 + 1) * 2, k = rng() % 8; vector<int> v(n); for (auto& x : v) x = rng() % (k + 1);
        if (Solution().minChanges(v, k) != brute(v, k)) { ok = false; cout << "FAIL 3224 brute\n"; break; }
    }
    if (ok) cout << "OK 3224\n";
}
