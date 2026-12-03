// LC 462 Minimum Moves to Equal Array Elements II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        int n = nums.size();
        nth_element(nums.begin(), nums.begin() + n / 2, nums.end());   // median in O(n) average
        long long med = nums[n / 2], moves = 0;
        for (int x : nums) moves += llabs((long long)x - med);         // sum of distances to the median
        return (int)moves;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long best = LLONG_MAX;
    for (int t = *min_element(a.begin(), a.end()); t <= *max_element(a.begin(), a.end()); t++) {
        long long s = 0; for (int x : a) s += llabs((long long)x - t); best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().minMoves2(a) == 2; }
    { vector<int> a{1,10,2,9}; ok &= Solution().minMoves2(a) == 16; }
    if (!ok) cout << "FAIL 462 example\n";
    mt19937 rng(89);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 41) - 20;
        auto c = a;
        if (Solution().minMoves2(c) != brute(a)) { ok = false; cout << "FAIL 462 brute\n"; }
    }
    if (ok) cout << "OK 462\n";
}
