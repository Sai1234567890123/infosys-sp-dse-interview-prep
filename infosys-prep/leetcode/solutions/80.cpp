// LC 80 Remove Duplicates from Sorted Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int k = 0;                                  // length of the kept prefix
        for (int x : nums)
            // keep x unless the kept prefix already ends with two copies of it
            if (k < 2 || nums[k - 2] != x) nums[k++] = x;
        return k;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    auto chk = [&](vector<int> a, vector<int> e) { int k = s.removeDuplicates(a); if (k != (int)e.size() || vector<int>(a.begin(), a.begin() + k) != e) ok = false; };
    chk({1,1,1,2,2,3}, {1,1,2,2,3});
    chk({0,0,1,1,1,1,2,3,3}, {0,0,1,1,2,3,3});
    mt19937 rng(22);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 5 - 2; sort(a.begin(), a.end());
        vector<int> e; map<int,int> c; for (int x : a) if (++c[x] <= 2) e.push_back(x);
        chk(a, e);
    }
    puts(ok ? "OK 80" : "FAIL 80");
}
