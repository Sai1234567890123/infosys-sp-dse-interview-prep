// LC 2789 Largest Element in an Array after Merge Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxArrayValue(vector<int>& nums) {
        long long cur = nums.back(), best = cur;
        for (int i = (int)nums.size() - 2; i >= 0; i--) {
            if (nums[i] <= cur) cur += nums[i];   // can merge into the block on its right
            else cur = nums[i];                    // too big: start a new block
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
long long bruteBest;
void dfs(vector<long long> v) {
    for (auto x : v) bruteBest = max(bruteBest, x);
    for (size_t i = 0; i + 1 < v.size(); i++) if (v[i] <= v[i + 1]) { auto u = v; u[i + 1] += u[i]; u.erase(u.begin() + i); dfs(u); }
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, long long exp) { long long r = Solution().maxArrayValue(v); if (r != exp) { ok = false; printf("FAIL 2789 got %lld exp %lld\n", r, exp); } };
    chk({2,3,7,9,3}, 21); chk({5,3,3}, 11);
    mt19937 rng(8);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 10 + 1;
        bruteBest = 0; dfs(vector<long long>(v.begin(), v.end())); chk(v, bruteBest);
    }
    if (ok) puts("OK 2789");
}
