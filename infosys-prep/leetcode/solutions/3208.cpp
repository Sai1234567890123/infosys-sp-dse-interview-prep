// LC 3208 Alternating Groups II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfAlternatingGroups(vector<int>& colors, int k) {
        int n = colors.size(), cnt = 0, run = 1;   // run = length of alternating streak ending at i
        // walk the circle once plus k-1 extra tiles so groups that wrap are seen
        for (int i = 1; i < n + k - 1; i++) {
            if (colors[i % n] != colors[(i - 1) % n]) run++;
            else run = 1;
            if (run >= k) cnt++;                   // window of k tiles ending at i is alternating
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int>& c, int k) {
    int n = c.size(), r = 0;
    for (int s = 0; s < n; s++) { bool g = true; for (int t = 1; t < k; t++) if (c[(s + t) % n] == c[(s + t - 1) % n]) g = false; r += g; }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> c{0,1,0,1,0}; ok &= Solution().numberOfAlternatingGroups(c,3) == 3; }
    { vector<int> c{0,1,0,0,1,0,1}; ok &= Solution().numberOfAlternatingGroups(c,6) == 2; }
    { vector<int> c{1,1,0,1}; ok &= Solution().numberOfAlternatingGroups(c,4) == 0; }
    mt19937 rng(29);
    for (int t = 0; t < 400 && ok; t++) { int n = 3 + rng() % 8, k = 3 + rng() % (n - 2); vector<int> c(n); for (auto& x : c) x = rng() % 2; ok &= Solution().numberOfAlternatingGroups(c,k) == brute(c,k); }
    puts(ok ? "OK 3208" : "FAIL 3208");
}
