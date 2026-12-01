// LC 801 Minimum Swaps To Make Sequences Increasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int keep = 0, swp = 1;   // min swaps for prefix with position i kept / swapped
        for (int i = 1; i < n; i++) {
            int nk = INT_MAX, ns = INT_MAX;
            if (nums1[i - 1] < nums1[i] && nums2[i - 1] < nums2[i]) {
                nk = min(nk, keep);        // both kept
                ns = min(ns, swp + 1);     // both swapped
            }
            if (nums1[i - 1] < nums2[i] && nums2[i - 1] < nums1[i]) {
                nk = min(nk, swp);         // previous swapped, this kept
                ns = min(ns, keep + 1);    // previous kept, this swapped
            }
            keep = nk; swp = ns;
        }
        return min(keep, swp);
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    int n = a.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> x = a, y = b;
        for (int i = 0; i < n; i++) if (m >> i & 1) swap(x[i], y[i]);
        bool good = true;
        for (int i = 1; i < n; i++) if (x[i] <= x[i - 1] || y[i] <= y[i - 1]) good = false;
        if (good) best = min(best, __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,5,4}, b{1,2,3,7}; if (Solution().minSwap(a, b) != 1) { ok = false; cout << "FAIL 801 ex1\n"; } }
    { vector<int> a{0,3,5,8,9}, b{2,1,4,6,9}; if (Solution().minSwap(a, b) != 1) { ok = false; cout << "FAIL 801 ex2\n"; } }
    mt19937 rng(3); int tested = 0;
    for (int t = 0; t < 20000 && tested < 300; t++) {
        int n = rng() % 7 + 2; vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 15; b[i] = rng() % 15; }
        int br = brute(a, b);
        if (br == INT_MAX) continue;   // problem guarantees a solution exists
        tested++;
        if (Solution().minSwap(a, b) != br) { ok = false; cout << "FAIL 801 brute\n"; break; }
    }
    if (ok) cout << "OK 801\n";
}
