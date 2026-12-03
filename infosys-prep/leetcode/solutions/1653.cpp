// LC 1653 Minimum Deletions to Make String Balanced
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDeletions(string s) {
        int bCount = 0;   // b's seen so far
        int dp = 0;       // min deletions to make the prefix balanced
        for (char c : s) {
            if (c == 'b') bCount++;                 // a 'b' at the end never breaks a balanced prefix
            else dp = min(dp + 1, bCount);          // delete this 'a', or delete every 'b' before it
        }
        return dp;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = n;
    for (int mask = 0; mask < (1 << n); mask++) {   // mask = kept characters
        string t; for (int i = 0; i < n; i++) if (mask >> i & 1) t += s[i];
        if (t.find("ba") == string::npos) best = min(best, n - (int)t.size());
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumDeletions("aababbab") == 2;
    ok &= Solution().minimumDeletions("bbaaaaabb") == 2;
    mt19937 rng(6);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; string s(n, 'a'); for (auto& c : s) c = rng() % 2 ? 'a' : 'b';
        if (Solution().minimumDeletions(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1653" : "FAIL 1653") << "\n";
}
