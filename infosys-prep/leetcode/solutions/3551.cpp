// LC 3551 Minimum Swaps to Sort by Digit Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static int ds(int x) { int s = 0; while (x) { s += x % 10; x /= 10; } return s; }
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // idx[p] = which original index must end up at position p
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            int da = ds(nums[a]), db = ds(nums[b]);
            return da != db ? da < db : nums[a] < nums[b];
        });
        vector<bool> seen(n, false);
        int swaps = 0;
        for (int i = 0; i < n; i++) {               // a cycle of length L needs L-1 swaps
            if (seen[i]) continue;
            int len = 0;
            for (int j = i; !seen[j]; j = idx[j]) { seen[j] = true; len++; }
            swaps += len - 1;
        }
        return swaps;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    vector<int> t = a;
    auto ds = [](int x) { int s = 0; while (x) { s += x % 10; x /= 10; } return s; };
    sort(t.begin(), t.end(), [&](int x, int y) { return ds(x) != ds(y) ? ds(x) < ds(y) : x < y; });
    map<vector<int>, int> d; queue<vector<int>> q; d[a] = 0; q.push(a);
    while (!q.empty()) {
        auto c = q.front(); q.pop(); if (c == t) return d[c];
        for (int i = 0; i < (int)c.size(); i++) for (int j = i + 1; j < (int)c.size(); j++) {
            auto e = c; swap(e[i], e[j]); if (!d.count(e)) { d[e] = d[c] + 1; q.push(e); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{37,100}; ok &= Solution().minSwaps(a) == 1; }
    { vector<int> a{22,14,33,7}; ok &= Solution().minSwaps(a) == 0; }
    { vector<int> a{18,43,34,16}; ok &= Solution().minSwaps(a) == 2; }
    mt19937 rng(11);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 60);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        if (Solution().minSwaps(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3551" : "FAIL 3551") << "\n";
}
