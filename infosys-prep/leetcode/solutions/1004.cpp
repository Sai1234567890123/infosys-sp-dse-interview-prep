// LC 1004 Max Consecutive Ones III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int l = 0, zeros = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            if (nums[r] == 0) zeros++;           // this zero would need a flip
            while (zeros > k) {                  // too many flips: drop elements from the left
                if (nums[l] == 0) zeros--;
                l++;
            }
            best = max(best, r - l + 1);         // window has at most k zeros
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) { int z = 0; for (int j = i; j < n; j++) { z += a[j] == 0; if (z <= k) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int exp) {
        int got = Solution().longestOnes(a, k);
        if (got != exp) { ok = false; cout << "FAIL 1004 got " << got << " exp " << exp << "\n"; }
    };
    chk({1,1,1,0,0,0,1,1,1,1,0}, 2, 6);
    chk({0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1}, 3, 10);
    mt19937 rng(103);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = rng() % 2;
        int k = rng() % (n + 1);
        chk(a, k, brute(a, k));
    }
    cout << (ok ? "OK 1004" : "FAIL 1004") << "\n";
}
