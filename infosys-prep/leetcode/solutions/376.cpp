// LC 376 Wiggle Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int up = 1, down = 1;   // longest wiggle ending with a rise / with a fall
        for (size_t i = 1; i < nums.size(); i++) {
            if (nums[i] > nums[i - 1]) up = down + 1;        // extend a sequence that ended falling
            else if (nums[i] < nums[i - 1]) down = up + 1;   // extend a sequence that ended rising
        }
        return max(up, down);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().wiggleMaxLength(v); if (r != exp) { ok = false; printf("FAIL 376 got %d exp %d\n", r, exp); } };
    chk({1,7,4,9,2,5}, 6); chk({1,17,5,10,13,15,10,5,16,8}, 7); chk({1,2,3,4,5,6,7,8,9}, 2);
    mt19937 rng(12);
    for (int t = 0; t < 300; t++) {   // brute: try every subsequence
        int n = rng() % 9 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 5;
        int best = 0;
        for (int m = 1; m < (1 << n); m++) { vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(v[i]);
            bool good = true; for (size_t i = 1; i < s.size(); i++) { int d = s[i] - s[i - 1]; if (d == 0) good = false; if (i >= 2 && (long long)d * (s[i - 1] - s[i - 2]) >= 0) good = false; }
            if (good) best = max(best, (int)s.size()); }
        chk(v, best);
    }
    if (ok) puts("OK 376");
}
