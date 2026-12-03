// LC 3012 Minimize Length of Array Using Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumArrayLength(vector<int>& nums) {
        int m = *min_element(nums.begin(), nums.end());
        // If some x is not a multiple of m, x % m is a new positive value smaller than m.
        // That unique minimum can then erase every other element (small % big = small): answer 1.
        for (int x : nums)
            if (x % m != 0) return 1;
        // Otherwise everything larger can be erased by m (m % x = m), leaving only copies of m.
        // Two copies of m turn into a 0, which is stuck: pair them up.
        int c = count(nums.begin(), nums.end(), m);
        return (c + 1) / 2;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    sort(a.begin(), a.end());
    set<vector<int>> seen{a}; queue<vector<int>> q; q.push(a); int best = a.size();
    while (!q.empty()) {
        auto v = q.front(); q.pop(); best = min(best, (int)v.size());
        int n = v.size();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && v[i] > 0 && v[j] > 0) {
            vector<int> w; for (int k = 0; k < n; k++) if (k != i && k != j) w.push_back(v[k]);
            w.push_back(v[i] % v[j]); sort(w.begin(), w.end());
            if (seen.insert(w).second) q.push(w);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,3,1}; ok &= Solution().minimumArrayLength(a) == 1; }
    { vector<int> a{5,5,5,10,5}; ok &= Solution().minimumArrayLength(a) == 2; }
    { vector<int> a{2,3,4}; ok &= Solution().minimumArrayLength(a) == 1; }
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); int base = 1 + rng() % 3;
        for (auto &x : a) x = (rng() % 2) ? base * (1 + rng() % 3) : 1 + rng() % 8;
        if (Solution().minimumArrayLength(a) != brute(a)) { ok = false; }
    }
    cout << (ok ? "OK 3012" : "FAIL 3012") << "\n";
}
