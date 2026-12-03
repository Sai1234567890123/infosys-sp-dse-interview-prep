// LC 77 Combinations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> res;
        vector<int> cur;
        function<void(int)> go = [&](int start) {
            if ((int)cur.size() == k) { res.push_back(cur); return; }
            // prune: need k - cur.size() more numbers, so start cannot go past n - need + 1
            for (int v = start; v <= n - (k - (int)cur.size()) + 1; v++) {
                cur.push_back(v);
                go(v + 1);                              // only larger numbers next: no duplicates
                cur.pop_back();
            }
        };
        go(1);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int k, vector<vector<int>> e) {
        auto r = Solution().combine(n, k); sort(r.begin(), r.end()); sort(e.begin(), e.end());
        if (r != e) ok = false, cout << "FAIL 77 ex\n";
    };
    chk(4, 2, {{1,2},{1,3},{1,4},{2,3},{2,4},{3,4}}); chk(1, 1, {{1}});
    for (int n = 1; n <= 10; n++) for (int k = 1; k <= n; k++) {   // compare with bitmask enumeration
        vector<vector<int>> e;
        for (int m = 0; m < (1 << n); m++) if (__builtin_popcount(m) == k) { vector<int> v; for (int i = 0; i < n; i++) if (m >> i & 1) v.push_back(i + 1); e.push_back(v); }
        auto r = Solution().combine(n, k); sort(r.begin(), r.end()); sort(e.begin(), e.end());
        if (r != e) { ok = false; cout << "FAIL 77 brute\n"; }
    }
    if (ok) cout << "OK 77\n";
}
