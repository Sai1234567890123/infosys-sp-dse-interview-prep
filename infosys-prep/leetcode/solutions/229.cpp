// LC 229 Majority Element II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        // at most 2 values can appear more than n/3 times: keep 2 candidates (Boyer-Moore)
        int c1 = 0, c2 = 1, v1 = 0, v2 = 0;
        for (int x : nums) {
            if (x == c1) v1++;
            else if (x == c2) v2++;
            else if (v1 == 0) { c1 = x; v1 = 1; }
            else if (v2 == 0) { c2 = x; v2 = 1; }
            else { v1--; v2--; }            // cancel three different values at once
        }
        // second pass: verify the candidates really exceed n/3
        int n = nums.size(), k1 = 0, k2 = 0;
        for (int x : nums) { if (x == c1) k1++; else if (x == c2) k2++; }
        vector<int> res;
        if (k1 > n / 3) res.push_back(c1);
        if (k2 > n / 3) res.push_back(c2);
        return res;
    }
};
// ---- tests ----
vector<int> norm(vector<int> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,2,3},{1},{1,2}}, out = {{3},{1},{1,2}};
    for (int i = 0; i < 3; i++) if (norm(Solution().majorityElement(in[i])) != norm(out[i])) { ok = false; cout << "FAIL 229 ex" << i + 1 << "\n"; }
    mt19937 rng(21);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 4) - 1;
        map<int,int> c; for (int x : a) c[x]++; vector<int> e; for (auto [k, v] : c) if (v > n / 3) e.push_back(k);
        if (norm(Solution().majorityElement(a)) != e) { ok = false; cout << "FAIL 229 brute\n"; }
    }
    if (ok) cout << "OK 229\n";
}
