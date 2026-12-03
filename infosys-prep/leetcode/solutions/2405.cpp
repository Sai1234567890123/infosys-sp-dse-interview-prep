// LC 2405 Optimal Partition of String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int partitionString(string s) {
        int parts = 1, mask = 0;   // mask = letters in the current substring
        for (char c : s) {
            int b = 1 << (c - 'a');
            if (mask & b) { parts++; mask = 0; }   // repeat: close the substring as late as possible
            mask |= b;
        }
        return parts;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().partitionString(s); if (r != exp) { ok = false; printf("FAIL 2405 got %d exp %d\n", r, exp); } };
    chk("abacaba", 4); chk("ssssss", 6);
    mt19937 rng(18);
    for (int t = 0; t < 400; t++) {   // brute: dp over cut positions
        int n = rng() % 10 + 1; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        vector<int> dp(n + 1, 1e9); dp[0] = 0;
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) { set<char> st(s.begin() + j, s.begin() + i); if ((int)st.size() == i - j) dp[i] = min(dp[i], dp[j] + 1); }
        chk(s, dp[n]);
    }
    if (ok) puts("OK 2405");
}
