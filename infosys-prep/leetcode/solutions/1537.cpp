// LC 1537 Get the Maximum Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum(vector<int>& nums1, vector<int>& nums2) {
        const long long MOD = 1e9 + 7;
        int i = 0, j = 0, n = nums1.size(), m = nums2.size();
        long long s1 = 0, s2 = 0;   // best path sums so far ending on array 1 / array 2 (since last common value)
        while (i < n || j < m) {
            if (j == m || (i < n && nums1[i] < nums2[j])) s1 += nums1[i++];
            else if (i == n || nums2[j] < nums1[i]) s2 += nums2[j++];
            else {                  // common value: both paths meet here, keep the better one for both
                long long best = max(s1, s2) + nums1[i];
                s1 = s2 = best;
                i++; j++;
            }
        }
        return (int)(max(s1, s2) % MOD);   // take the modulus only at the end (compare real sums)
    }
};
// ---- tests ----
vector<int> A[2];
long long rec(int a, int i) {
    long long v = A[a][i], best = 0;
    if (i + 1 < (int)A[a].size()) best = max(best, rec(a, i + 1));
    auto it = lower_bound(A[1 - a].begin(), A[1 - a].end(), v);
    if (it != A[1 - a].end() && *it == v) { int j = it - A[1 - a].begin(); if (j + 1 < (int)A[1 - a].size()) best = max(best, rec(1 - a, j + 1)); }
    return v + best;
}
vector<int> randSorted(mt19937& rng, int n, int mx) {
    set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % mx);
    return vector<int>(s.begin(), s.end());
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> b, long long exp) { int r = Solution().maxSum(a, b); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({2,4,5,8,10}, {4,6,8,9}, 30);
    chk({1,3,5,7,9}, {3,5,100}, 109);
    chk({1,2,3,4,5}, {6,7,8,9,10}, 40);
    mt19937 rng(41);
    for (int it = 0; it < 400 && ok; it++) {
        A[0] = randSorted(rng, 1 + rng() % 7, 15); A[1] = randSorted(rng, 1 + rng() % 7, 15);
        long long e = max(rec(0, 0), rec(1, 0));
        chk(A[0], A[1], e);
    }
    cout << (ok ? "OK 1537" : "FAIL 1537") << "\n";
}
