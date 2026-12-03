// LC 3187 Peaks in Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> bit;                                   // Fenwick tree over peak flags
    void add(int i, int v) { for (i++; i < (int)bit.size(); i += i & -i) bit[i] += v; }
    int sum(int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += bit[i]; return s; }   // flags[0..i]
public:
    vector<int> countOfPeaks(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        bit.assign(n + 1, 0);
        vector<int> flag(n, 0);
        auto isPeak = [&](int i) { return i > 0 && i < n - 1 && nums[i] > nums[i - 1] && nums[i] > nums[i + 1]; };
        auto refresh = [&](int i) {                    // recompute flag[i] and push the change into the BIT
            if (i < 0 || i >= n) return;
            int f = isPeak(i);
            if (f != flag[i]) { add(i, f - flag[i]); flag[i] = f; }
        };
        for (int i = 0; i < n; i++) refresh(i);
        vector<int> ans;
        for (auto &q : queries) {
            if (q[0] == 1) {
                int l = q[1], r = q[2];
                // the ends of the subarray can never be peaks, so count only l+1..r-1
                ans.push_back(r - l < 2 ? 0 : sum(r - 1) - sum(l));
            } else {
                nums[q[1]] = q[2];
                for (int i = q[1] - 1; i <= q[1] + 1; i++) refresh(i);   // only neighbours can change
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, vector<vector<int>> qs) {
    vector<int> r;
    for (auto &q : qs) {
        if (q[0] == 1) { int c = 0; for (int i = q[1] + 1; i < q[2]; i++) if (a[i] > a[i-1] && a[i] > a[i+1]) c++; r.push_back(c); }
        else a[q[1]] = q[2];
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{3,1,4,2,5}; vector<vector<int>> q{{2,3,4},{1,0,4}}; ok &= Solution().countOfPeaks(a, q) == vector<int>{0}; }
    { vector<int> a{4,1,4,2,1,5}; vector<vector<int>> q{{2,2,4},{1,0,2},{1,0,4}}; ok &= Solution().countOfPeaks(a, q) == vector<int>{0,1}; }
    mt19937 rng(3187);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 + rng() % 8; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 5;
        vector<vector<int>> qs;
        for (int k = 0; k < 15; k++) {
            if (rng() % 2) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); qs.push_back({1, l, r}); }
            else qs.push_back({2, (int)(rng() % n), 1 + (int)(rng() % 5)});
        }
        vector<int> b = a;
        if (Solution().countOfPeaks(b, qs) != brute(a, qs)) { ok = false; cout << "FAIL 3187 brute\n"; }
    }
    cout << (ok ? "OK 3187" : "FAIL 3187") << "\n";
}
