// LC 2734 Lexicographically Smallest String After Substring Operation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string smallestString(string s) {
        int n = s.size(), i = 0;
        while (i < n && s[i] == 'a') i++;          // skip leading 'a' (they would become 'z')
        if (i == n) { s[n - 1] = 'z'; return s; }  // all 'a': must change something, change the last
        while (i < n && s[i] != 'a') { s[i]--; i++; }   // decrement until the next 'a'
        return s;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, string exp) { string r = Solution().smallestString(s); if (r != exp) { ok = false; printf("FAIL 2734 %s got %s exp %s\n", s.c_str(), r.c_str(), exp.c_str()); } };
    chk("cbabc", "baabc"); chk("aa", "az"); chk("acbbc", "abaab"); chk("leetcode", "kddsbncd");
    mt19937 rng(5);
    for (int t = 0; t < 400; t++) {   // brute: try every non-empty substring
        int n = rng() % 7 + 1; string s(n, 'a'); for (auto &c : s) c = 'a' + rng() % 3;
        string best = "";
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) { string u = s; for (int k = l; k <= r; k++) u[k] = u[k] == 'a' ? 'z' : u[k] - 1; if (best.empty() || u < best) best = u; }
        chk(s, best);
    }
    if (ok) puts("OK 2734");
}
