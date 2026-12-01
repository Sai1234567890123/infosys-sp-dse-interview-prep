// LC 1094 Car Pooling
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        int diff[1001] = {0};                        // change in passengers at each km
        for (auto& t : trips) {
            diff[t[1]] += t[0];                      // board at from
            diff[t[2]] -= t[0];                      // leave at to (seat is free again there)
        }
        int cur = 0;
        for (int x = 0; x <= 1000; x++) {
            cur += diff[x];
            if (cur > capacity) return false;
        }
        return true;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> t = {{2,1,5},{3,3,7}};
    ok &= sol.carPooling(t, 4) == false;
    ok &= sol.carPooling(t, 5) == true;
    mt19937 rng(43);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 6 + 1, cap = rng() % 10 + 1; vector<vector<int>> tr;
        for (int i = 0; i < n; i++) { int f = rng() % 10, to = f + rng() % 5 + 1; tr.push_back({(int)(rng() % 5 + 1), f, to}); }
        bool br = true;
        for (int x = 0; x <= 20; x++) { int c = 0; for (auto& q : tr) if (q[1] <= x && x < q[2]) c += q[0]; if (c > cap) br = false; }
        if (sol.carPooling(tr, cap) != br) ok = false;
    }
    puts(ok ? "OK 1094" : "FAIL 1094");
}
