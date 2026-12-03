// LC 442 Find All Duplicates in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findDuplicates(vector<int>& nums) {
        vector<int> res;
        for (int i = 0; i < (int)nums.size(); i++) {
            int v = abs(nums[i]);          // original value (sign may have been flipped)
            if (nums[v - 1] < 0) res.push_back(v);   // slot already marked: second time we see v
            else nums[v - 1] = -nums[v - 1];         // mark "v seen" by negating slot v-1
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [](vector<int> a, vector<int> e) { auto r = Solution().findDuplicates(a); sort(r.begin(), r.end()); sort(e.begin(), e.end()); return r == e; };
    ok &= chk({4,3,2,7,8,2,3,1}, {2,3});
    ok &= chk({1,1,2}, {1});
    ok &= chk({1}, {});
    mt19937 rng(442);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> pool(n); iota(pool.begin(), pool.end(), 1); shuffle(pool.begin(), pool.end(), rng);
        vector<int> vals, exp;
        for (int v : pool) {
            if ((int)vals.size() == n) break;
            vals.push_back(v);
            if ((int)vals.size() < n && rng() % 3 == 0) { vals.push_back(v); exp.push_back(v); }   // v appears twice
        }
        shuffle(vals.begin(), vals.end(), rng);
        if (!chk(vals, exp)) ok = false;
    }
    cout << (ok ? "OK 442" : "FAIL 442") << "\n";
}
