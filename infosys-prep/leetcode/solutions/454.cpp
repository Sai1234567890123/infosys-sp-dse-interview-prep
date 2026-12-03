// LC 454 4Sum II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        unordered_map<int, int> ab;                  // count of every a + b
        for (int a : nums1) for (int b : nums2) ab[a + b]++;
        int res = 0;
        for (int c : nums3) for (int d : nums4) {
            auto it = ab.find(-(c + d));             // need a + b == -(c + d)
            if (it != ab.end()) res += it->second;
        }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2}, b = {-2,-1}, c = {-1,2}, d = {0,2};
    ok &= sol.fourSumCount(a, b, c, d) == 2;
    vector<int> z = {0};
    ok &= sol.fourSumCount(z, z, z, z) == 1;
    mt19937 rng(9);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1; vector<int> v[4];
        for (auto& x : v) { x.resize(n); for (int& y : x) y = int(rng() % 9) - 4; }
        int br = 0;
        for (int p : v[0]) for (int q : v[1]) for (int r : v[2]) for (int s : v[3]) br += (p + q + r + s == 0);
        if (sol.fourSumCount(v[0], v[1], v[2], v[3]) != br) ok = false;
    }
    puts(ok ? "OK 454" : "FAIL 454");
}
