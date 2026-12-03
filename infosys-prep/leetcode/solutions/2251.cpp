// LC 2251 Number of Flowers in Full Bloom
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> fullBloomFlowers(vector<vector<int>>& flowers, vector<int>& people) {
        vector<int> starts, ends;
        for (auto& f : flowers) { starts.push_back(f[0]); ends.push_back(f[1]); }
        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());
        vector<int> ans;
        for (int t : people) {
            // blooming at t = (started at or before t) - (ended strictly before t)
            int started = upper_bound(starts.begin(), starts.end(), t) - starts.begin();
            int ended = lower_bound(ends.begin(), ends.end(), t) - ends.begin();
            ans.push_back(started - ended);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> f, vector<int> p, vector<int> want, const char* tag) {
        auto r = Solution().fullBloomFlowers(f, p);
        if (r != want) { ok = false; cout << "FAIL 2251 " << tag << "\n"; }
    };
    chk({{1,6},{3,7},{9,12},{4,13}}, {2,3,7,11}, {1,2,2,2}, "ex1");
    chk({{1,10},{3,3}}, {3,3,2}, {2,2,1}, "ex2");
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 8, n = 1 + rng() % 8;
        vector<vector<int>> f(m); vector<int> p(n), want(n, 0);
        for (auto& x : f) { int a = 1 + rng() % 12, b = 1 + rng() % 12; x = {min(a, b), max(a, b)}; }
        for (auto& x : p) x = 1 + rng() % 13;
        for (int i = 0; i < n; i++) for (auto& x : f) want[i] += (x[0] <= p[i] && p[i] <= x[1]);
        chk(f, p, want, "brute");
    }
    cout << (ok ? "OK 2251" : "FAIL 2251") << "\n";
}
