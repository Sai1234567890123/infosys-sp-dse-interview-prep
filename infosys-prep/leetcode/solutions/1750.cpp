// LC 1750 Minimum Length of String After Deleting Similar Ends
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumLength(string s) {
        int l = 0, r = (int)s.size() - 1;
        while (l < r && s[l] == s[r]) {      // both ends equal and they are different positions
            char c = s[l];
            while (l <= r && s[l] == c) l++; // eat the whole run of c on the left
            while (r >= l && s[r] == c) r--; // eat the whole run of c on the right (stop at l)
        }
        return r - l + 1;                    // may be 0 when everything was removed
    }
};
// ---- tests ----
map<pair<int,int>, int> memo;
string S;
int brute(int l, int r) {                    // min length of S[l..r]
    if (l > r) return 0;
    auto key = make_pair(l, r);
    if (memo.count(key)) return memo[key];
    int best = r - l + 1;
    if (l < r && S[l] == S[r]) {
        char c = S[l];
        for (int p = l; p < r && S[p] == c; p++)          // prefix S[l..p]
            for (int q = r; q > p && S[q] == c; q--)      // suffix S[q..r], q > p (no overlap)
                best = min(best, brute(p + 1, q - 1));
    }
    return memo[key] = best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) {
        int got = Solution().minimumLength(s);
        if (got != exp) { ok = false; cout << "FAIL 1750 " << s << " got " << got << " exp " << exp << "\n"; }
    };
    chk("ca", 2); chk("cabaabac", 0); chk("aabccabba", 3);
    mt19937 rng(3);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; S.clear();
        for (int i = 0; i < n; i++) S += char('a' + rng() % 3);
        memo.clear();
        chk(S, brute(0, n - 1));
    }
    cout << (ok ? "OK 1750" : "FAIL 1750") << "\n";
}
