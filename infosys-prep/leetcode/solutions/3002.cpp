// LC 3002 Maximum Size of a Set After Removals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumSetSize(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size(), half = n / 2;
        unordered_set<int> s1(nums1.begin(), nums1.end()), s2(nums2.begin(), nums2.end());
        int common = 0;
        for (int x : s1) if (s2.count(x)) common++;
        int only1 = s1.size() - common, only2 = s2.size() - common;
        int a = min(only1, half), b = min(only2, half);   // each array first keeps values only it has
        // remaining slots (half-a)+(half-b) can be filled by shared values
        return min(a + b + common, n);
    }
};
// ---- tests ----
int brute(const vector<int>& a, const vector<int>& b) {
    int n = a.size(), best = 0;
    for (int m1 = 0; m1 < (1 << n); m1++) if (__builtin_popcount(m1) == n / 2)
        for (int m2 = 0; m2 < (1 << n); m2++) if (__builtin_popcount(m2) == n / 2) {
            set<int> s; for (int i = 0; i < n; i++) { if (m1 >> i & 1) s.insert(a[i]); if (m2 >> i & 1) s.insert(b[i]); }
            best = max(best, (int)s.size());
        }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,2}, b{1,1,1,1}; ok &= Solution().maximumSetSize(a, b) == 2; }
    { vector<int> a{1,2,3,4,5,6}, b{2,3,2,3,2,3}; ok &= Solution().maximumSetSize(a, b) == 5; }
    { vector<int> a{1,1,2,2,3,3}, b{4,4,5,5,6,6}; ok &= Solution().maximumSetSize(a, b) == 6; }
    mt19937 rng(14);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 * (1 + rng() % 3); vector<int> a(n), b(n);
        for (auto& x : a) x = 1 + rng() % 6;
        for (auto& x : b) x = 1 + rng() % 6;
        if (Solution().maximumSetSize(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 3002" : "FAIL 3002") << "\n";
}
