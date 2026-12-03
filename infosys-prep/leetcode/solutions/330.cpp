// LC 330 Patching Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPatches(vector<int>& nums, int n) {
        long long reach = 0;        // every sum in [1, reach] can already be formed
        int patches = 0;
        size_t i = 0;
        while (reach < n) {
            if (i < nums.size() && nums[i] <= reach + 1) {
                reach += nums[i++];                 // nums[i] extends the range to [1, reach + nums[i]]
            } else {
                reach += reach + 1;                 // patch reach+1: the biggest value that leaves no gap
                patches++;
            }
        }
        return patches;
    }
};
// ---- tests ----
bool covers(const vector<int>& a, int n) {
    vector<char> can(n + 1, 0); can[0] = 1;
    for (int x : a) for (int s = n; s >= x; s--) if (can[s - x]) can[s] = 1;
    for (int s = 1; s <= n; s++) if (!can[s]) return false;
    return true;
}
bool tryAdd(vector<int>& a, int left, int from, int n) {   // add `left` more values (non-decreasing, from `from`)
    if (left == 0) return covers(a, n);
    for (int v = from; v <= n; v++) { a.push_back(v); bool r = tryAdd(a, left - 1, v, n); a.pop_back(); if (r) return true; }
    return false;
}
int brute(vector<int> a, int n) { for (int p = 0;; p++) if (tryAdd(a, p, 1, n)) return p; }
int main() {
    bool ok = true;
    { vector<int> a{1,3}; ok &= Solution().minPatches(a, 6) == 1; }
    { vector<int> a{1,5,10}; ok &= Solution().minPatches(a, 20) == 2; }
    { vector<int> a{1,2,2}; ok &= Solution().minPatches(a, 5) == 0; }
    { vector<int> a{1,2,31,33}; ok &= Solution().minPatches(a, INT_MAX) == 28; }   // reach must not overflow
    if (!ok) cout << "FAIL 330 example\n";
    mt19937 rng(131);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 14; vector<int> a(m); for (auto &x : a) x = 1 + rng() % 10;
        sort(a.begin(), a.end());
        if (Solution().minPatches(a, n) != brute(a, n)) { ok = false; cout << "FAIL 330 brute\n"; }
    }
    if (ok) cout << "OK 330\n";
}
