// LC 1855 Maximum Distance Between a Pair of Values
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(vector<int>& nums1, vector<int>& nums2) {
        int i = 0, j = 0, best = 0;
        int n1 = nums1.size(), n2 = nums2.size();
        while (i < n1 && j < n2) {
            if (nums1[i] > nums2[j]) {
                i++;                         // nums2[j] too small for i; a later i has a smaller value
            } else {
                best = max(best, j - i);     // if j < i this is negative and changes nothing
                j++;                         // try to stretch j further right
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    int best = 0;
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = i; j < (int)b.size(); j++)
            if (a[i] <= b[j]) best = max(best, j - i);
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, int exp) {
        int got = Solution().maxDistance(a, b);
        if (got != exp) { ok = false; cout << "FAIL 1855 got " << got << " exp " << exp << "\n"; }
    };
    chk({55,30,5,4,2}, {100,20,10,10,5}, 2);
    chk({2,2,2}, {10,10,1}, 1);
    chk({30,29,19,5}, {25,25,25,25,25}, 2);
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int n1 = 1 + rng() % 8, n2 = 1 + rng() % 8;
        vector<int> a(n1), b(n2);
        for (auto &x : a) x = 1 + rng() % 10;
        for (auto &x : b) x = 1 + rng() % 10;
        sort(a.rbegin(), a.rend()); sort(b.rbegin(), b.rend());
        chk(a, b, brute(a, b));
    }
    cout << (ok ? "OK 1855" : "FAIL 1855") << "\n";
}
