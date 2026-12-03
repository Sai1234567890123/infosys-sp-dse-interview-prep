// LC 3132 Find the Integer Added to Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumAddedInteger(vector<int>& nums1, vector<int>& nums2) {
        sort(nums1.begin(), nums1.end());
        sort(nums2.begin(), nums2.end());
        int n = nums1.size(), m = nums2.size(), best = INT_MAX;
        // only 2 elements are removed, so nums2's minimum comes from nums1[0], [1] or [2]
        for (int i = 0; i < 3 && i < n; i++) {
            int x = nums2[0] - nums1[i];
            // check that nums2 - x is a subsequence of sorted nums1 (two pointers)
            int j = 0;
            for (int p = 0; p < n && j < m; p++)
                if (nums1[p] + x == nums2[j]) j++;
            if (j == m) best = min(best, x);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b) {
    int n = a.size(), best = INT_MAX; sort(b.begin(), b.end());
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        vector<int> c; for (int k = 0; k < n; k++) if (k != i && k != j) c.push_back(a[k]);
        sort(c.begin(), c.end()); int x = b[0] - c[0]; bool good = true;
        for (size_t k = 0; k < c.size(); k++) if (c[k] + x != b[k]) good = false;
        if (good) best = min(best, x);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> a = {{4,20,16,12,8},{3,5,5,3}}, b = {{14,18,10},{7,7}}; vector<int> out = {-2,2};
    for (int i = 0; i < 2; i++) if (Solution().minimumAddedInteger(a[i], b[i]) != out[i]) { ok = false; cout << "FAIL 3132 ex" << i + 1 << "\n"; }
    mt19937 rng(26);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 6 + 3; vector<int> x(n); for (auto& v : x) v = rng() % 10;
        vector<int> y = x; shuffle(y.begin(), y.end(), rng); y.resize(n - 2); int add = (int)(rng() % 11) - 5; for (auto& v : y) v += add;
        shuffle(y.begin(), y.end(), rng);
        if (Solution().minimumAddedInteger(x, y) != brute(x, y)) { ok = false; cout << "FAIL 3132 brute\n"; }
    }
    if (ok) cout << "OK 3132\n";
}
