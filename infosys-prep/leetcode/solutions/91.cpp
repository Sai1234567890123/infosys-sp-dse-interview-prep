// LC 91 Decode Ways
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numDecodings(string s) {
        int n = s.size();
        // dp[i] = ways to decode the first i characters
        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            if (s[i-1] != '0') dp[i] += dp[i-1];               // one digit 1..9
            if (i >= 2) {
                int two = (s[i-2] - '0') * 10 + (s[i-1] - '0');
                if (two >= 10 && two <= 26) dp[i] += dp[i-2];   // two digits 10..26 (no leading 0)
            }
        }
        return dp[n];
    }
};
// ---- tests ----
long long brute(const string& s, int i) {
    if (i == (int)s.size()) return 1;
    if (s[i] == '0') return 0;
    long long r = brute(s, i+1);
    if (i + 1 < (int)s.size() && stoi(s.substr(i, 2)) <= 26) r += brute(s, i+2);
    return r;
}
int main() {
    bool ok = true;
    vector<pair<string,int>> ex = {{"12",2},{"226",3},{"06",0},{"11106",2},{"10",1},{"30",0}};
    for (auto& [s, e] : ex) if (Solution().numDecodings(s) != e) { ok = false; printf("FAIL 91 example %s\n", s.c_str()); }
    mt19937 rng(15);
    for (int it = 0; it < 500; it++) {
        string s(rng()%12+1, '0'); for (auto& c : s) c = "0123456789122"[rng()%13];
        if (Solution().numDecodings(s) != brute(s, 0)) { ok = false; printf("FAIL 91 brute %s\n", s.c_str()); break; }
    }
    if (ok) printf("OK 91\n");
}
