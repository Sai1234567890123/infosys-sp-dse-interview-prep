// LC 2207 Maximize Number of Subsequences in a String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSubsequenceCount(string text, string pattern) {
        char a = pattern[0], b = pattern[1];
        long long cntA = 0, cntB = 0, pairs = 0;
        for (char c : text) {
            if (c == b) { pairs += cntA; cntB++; }   // every earlier a pairs with this b
            if (c == a) cntA++;                      // count a after b so a==b is handled right
        }
        // best insertion: an 'a' at the very front or a 'b' at the very end
        return pairs + max(cntA, cntB);
    }
};
// ---- tests ----
long long countSub(const string &s, char a, char b) { long long ca = 0, r = 0; for (char c : s) { if (c == b) r += ca; if (c == a) ca++; } return r; }
int main() {
    bool ok = true;
    auto chk = [&](string t, string p, long long exp) { long long r = Solution().maximumSubsequenceCount(t, p); if (r != exp) { ok = false; printf("FAIL 2207 %s %s got %lld exp %lld\n", t.c_str(), p.c_str(), r, exp); } };
    chk("abdcdbc", "ac", 4); chk("aabb", "ab", 6);
    mt19937 rng(17);
    for (int t = 0; t < 400; t++) {   // brute: insert each pattern char at each position
        int n = rng() % 7 + 1; string s(n, 'a'); for (auto &c : s) c = 'a' + rng() % 3;
        string p = {char('a' + rng() % 3), char('a' + rng() % 3)};
        long long best = 0;
        for (int k = 0; k < 2; k++) for (int pos = 0; pos <= n; pos++) { string u = s.substr(0, pos) + p[k] + s.substr(pos); best = max(best, countSub(u, p[0], p[1])); }
        chk(s, p, best);
    }
    if (ok) puts("OK 2207");
}
