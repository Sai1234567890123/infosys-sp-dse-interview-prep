// LC 870 Advantage Shuffle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> advantageCount(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> a = nums1;
        sort(a.begin(), a.end());
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int i, int j) { return nums2[i] < nums2[j]; });
        vector<int> res(n);
        int lo = 0, hi = n - 1;                    // ends of the unused part of sorted nums1
        for (int k = n - 1; k >= 0; k--) {         // nums2 values from largest to smallest
            int i = idx[k];
            if (a[hi] > nums2[i]) res[i] = a[hi--]; // our largest wins: use it here
            else res[i] = a[lo++];                  // cannot win: sacrifice our smallest
        }
        return res;
    }
};
// ---- tests ----
int adv(const vector<int>& a, const vector<int>& b) { int c = 0; for (size_t i = 0; i < a.size(); i++) c += a[i] > b[i]; return c; }
bool isPerm(vector<int> a, vector<int> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int bestAdv(vector<int> a, const vector<int>& b) { sort(a.begin(), a.end()); int best = 0; do best = max(best, adv(a, b)); while (next_permutation(a.begin(), a.end())); return best; }
int main() {
    bool ok = true;
    vector<vector<int>> A = {{2,7,11,15},{12,24,8,32}}, B = {{1,10,4,11},{13,25,32,11}}, O = {{2,11,7,15},{24,32,8,12}};
    for (int i = 0; i < 2; i++) { vector<int> r = Solution().advantageCount(A[i], B[i]);
        if (!isPerm(r, A[i]) || adv(r, B[i]) != adv(O[i], B[i])) { ok = false; cout << "FAIL 870 ex" << i + 1 << "\n"; } }
    mt19937 rng(31);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 7 + 1; vector<int> a(n), b(n); for (auto& x : a) x = rng() % 6; for (auto& x : b) x = rng() % 6;
        vector<int> r = Solution().advantageCount(a, b);
        if (!isPerm(r, a) || adv(r, b) != bestAdv(a, b)) { ok = false; cout << "FAIL 870 brute\n"; }
    }
    if (ok) cout << "OK 870\n";
}
