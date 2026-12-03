// LC 3011 Find if Array Can Be Sorted
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canSortArray(vector<int>& nums) {
        // elements can only move inside a maximal run of equal popcount, so each run can be sorted
        // on its own but runs never mix: need max(previous run) <= min(current run)
        int prevMax = 0, curMin = 0, curMax = 0, curBits = -1;
        for (int x : nums) {
            int b = __builtin_popcount(x);
            if (b != curBits) {                       // a new run starts
                prevMax = curMax;
                curBits = b; curMin = curMax = x;
            } else {
                curMin = min(curMin, x); curMax = max(curMax, x);
            }
            if (curMin < prevMax) return false;       // something in this run must go left of the previous run
        }
        return true;
    }
};
// ---- tests ----
bool brute(const vector<int>& a) {                    // BFS over all reachable arrays
    set<vector<int>> seen{a}; queue<vector<int>> q; q.push(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop();
        if (is_sorted(v.begin(), v.end())) return true;
        for (size_t i = 0; i + 1 < v.size(); i++) if (__builtin_popcount(v[i]) == __builtin_popcount(v[i + 1])) {
            auto w = v; swap(w[i], w[i + 1]); if (seen.insert(w).second) q.push(w);
        }
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{8,4,2,30,15}; ok &= Solution().canSortArray(a) == true; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().canSortArray(a) == true; }
    { vector<int> a{3,16,8,4,2}; ok &= Solution().canSortArray(a) == false; }
    if (!ok) cout << "FAIL 3011 example\n";
    mt19937 rng(107);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 16;
        if (Solution().canSortArray(a) != brute(a)) { ok = false; cout << "FAIL 3011 brute\n"; }
    }
    if (ok) cout << "OK 3011\n";
}
