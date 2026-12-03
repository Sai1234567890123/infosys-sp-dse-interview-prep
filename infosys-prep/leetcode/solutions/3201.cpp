// LC 3201 Find the Maximum Length of Valid Subsequence I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(vector<int>& nums) {
        // all adjacent pair sums share one parity  =>  either every element has the same parity
        // (pair sums even) or parities alternate (pair sums odd)
        int even = 0, odd = 0, alt = 0, last = -1;
        for (int x : nums) {
            int p = x % 2;
            if (p == 0) even++; else odd++;
            if (p != last) { alt++; last = p; }   // greedy: take every parity switch
        }
        return max({even, odd, alt});
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maximumLength(v); if (r != exp) { ok = false; printf("FAIL 3201 got %d exp %d\n", r, exp); } };
    chk({1,2,3,4}, 4); chk({1,2,1,1,2,1,2}, 6); chk({1,3}, 2);
    mt19937 rng(12);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 2; vector<int> v(n); for (auto& x : v) x = rng() % 9 + 1;
        int b = 0;
        for (int m = 1; m < (1 << n); m++) { vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(v[i]);
            bool g = true; for (size_t i = 2; i < s.size(); i++) if ((s[i-2] + s[i-1]) % 2 != (s[i-1] + s[i]) % 2) g = false;
            if (g) b = max(b, (int)s.size()); }
        chk(v, b);
    }
    if (ok) puts("OK 3201");
}
