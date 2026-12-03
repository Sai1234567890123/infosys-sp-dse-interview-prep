// LC 491 Non-decreasing Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> res;
    vector<int> path;
    void dfs(const vector<int>& a, int start) {
        if (path.size() >= 2) res.push_back(path);
        bool used[201] = {false};                     // values already tried at THIS position (avoids duplicates)
        for (int i = start; i < (int)a.size(); i++) {
            if (!path.empty() && a[i] < path.back()) continue;   // keep it non-decreasing
            if (used[a[i] + 100]) continue;           // same value here would build the same subsequences
            used[a[i] + 100] = true;
            path.push_back(a[i]);
            dfs(a, i + 1);
            path.pop_back();
        }
    }
public:
    vector<vector<int>> findSubsequences(vector<int>& nums) {
        res.clear(); path.clear();
        dfs(nums, 0);
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<int>& a) {
    int n = a.size(); set<vector<int>> s;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> v; for (int i = 0; i < n; i++) if (mask >> i & 1) v.push_back(a[i]);
        if (v.size() >= 2 && is_sorted(v.begin(), v.end())) s.insert(v);
    }
    return vector<vector<int>>(s.begin(), s.end());
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<vector<int>> exp) {
        auto r = Solution().findSubsequences(a);
        sort(r.begin(), r.end()); sort(exp.begin(), exp.end());
        if (r != exp) { ok = false; cout << "mismatch\n"; }
    };
    chk({4,6,7,7}, {{4,6},{4,6,7},{4,6,7,7},{4,7},{4,7,7},{6,7},{6,7,7},{7,7}});
    chk({4,4,3,2,1}, {{4,4}});
    mt19937 rng(67);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 7) - 3;
        chk(a, brute(a));
    }
    cout << (ok ? "OK 491" : "FAIL 491") << "\n";
}
