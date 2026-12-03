// LC 1567 Maximum Length of Subarray With Positive Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMaxLen(vector<int>& nums) {
        // pos / neg = length of the longest subarray ending here with positive / negative product
        int pos = 0, neg = 0, best = 0;
        for (int x : nums) {
            if (x == 0) { pos = neg = 0; }
            else if (x > 0) {
                pos = pos + 1;
                neg = neg ? neg + 1 : 0;
            } else {                                  // a negative swaps the two roles
                int np = neg ? neg + 1 : 0;
                int nn = pos + 1;
                pos = np; neg = nn;
            }
            best = max(best, pos);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,-2,-3,4}, b = {0,1,-2,-3,-4}, c = {-1,-2,-3,0,1};
    ok &= sol.getMaxLen(a) == 4;
    ok &= sol.getMaxLen(b) == 3;
    ok &= sol.getMaxLen(c) == 2;
    mt19937 rng(61);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (int& x : v) x = int(rng() % 5) - 2;
        int br = 0;
        for (int i = 0; i < n; i++) { int sg = 1; for (int j = i; j < n; j++) { sg *= (v[j] > 0) - (v[j] < 0); if (sg > 0) br = max(br, j - i + 1); } }
        if (sol.getMaxLen(v) != br) ok = false;
    }
    puts(ok ? "OK 1567" : "FAIL 1567");
}
