// LC 3164 Find the Number of Good Pairs II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        int mx = *max_element(nums1.begin(), nums1.end());
        vector<int> cnt1(mx + 1, 0);
        for (int x : nums1) cnt1[x]++;
        unordered_map<int, int> cnt2;
        for (int y : nums2) cnt2[y]++;
        long long ans = 0;
        // good pair: nums1[i] is a multiple of nums2[j]*k; walk the multiples of each distinct step
        for (auto &[y, c] : cnt2) {
            long long step = (long long)y * k;
            long long hits = 0;
            for (long long m = step; m <= mx; m += step) hits += cnt1[m];
            ans += hits * c;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,3,4}, b{1,3,4}; if (s.numberOfPairs(a, b, 1) != 5) ok = false; }
    { vector<int> a{1,2,4,12}, b{2,4}; if (s.numberOfPairs(a, b, 3) != 2) ok = false; }
    mt19937 rng(13);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1, k = rng() % 4 + 1; vector<int> a(n), b(m);
        for (auto &x : a) x = rng() % 50 + 1;
        for (auto &x : b) x = rng() % 10 + 1;
        long long e = 0; for (int x : a) for (int y : b) if (x % (y * k) == 0) e++;
        if (s.numberOfPairs(a, b, k) != e) ok = false;
    }
    puts(ok ? "OK 3164" : "FAIL 3164");
}
