// LC 2150 Find All Lonely Numbers in the Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findLonely(vector<int>& nums) {
        unordered_map<int, int> cnt;
        for (int v : nums) cnt[v]++;
        vector<int> res;
        for (int v : nums)
            // appears once and neither neighbour value is present
            if (cnt[v] == 1 && !cnt.count(v - 1) && !cnt.count(v + 1)) res.push_back(v);
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a) { vector<int> r; for (int x : a) { int c = 0, adj = 0; for (int y : a) { c += y == x; adj += (y == x - 1 || y == x + 1); } if (c == 1 && !adj) r.push_back(x); } return r; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> exp) { auto r = Solution().findLonely(a); sort(r.begin(), r.end()); sort(exp.begin(), exp.end()); if (r != exp) { ok = false; puts("FAIL 2150"); } };
    chk({10,6,5,8}, {10,8}); chk({1,3,5,3}, {1,5});
    mt19937 rng(20);
    for (int t = 0; t < 400; t++) { int n = rng() % 8 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 10; chk(a, brute(a)); }
    if (ok) puts("OK 2150");
}
