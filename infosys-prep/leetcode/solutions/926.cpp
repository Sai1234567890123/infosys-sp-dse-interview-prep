// LC 926 Flip String to Monotone Increasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlipsMonoIncr(string s) {
        int ones = 0;      // 1s seen so far
        int flips = 0;     // min flips to make the prefix monotone
        for (char c : s) {
            if (c == '1') ones++;                 // a 1 at the end never breaks a monotone prefix
            else flips = min(flips + 1, ones);    // flip this 0 to 1, or flip every earlier 1 to 0
        }
        return flips;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = INT_MAX;
    for (int k = 0; k <= n; k++) {                // first k chars become 0, rest become 1
        int f = 0; for (int i = 0; i < n; i++) f += (i < k) ? (s[i] == '1') : (s[i] == '0');
        best = min(best, f);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minFlipsMonoIncr("00110") == 1;
    ok &= Solution().minFlipsMonoIncr("010110") == 2;
    ok &= Solution().minFlipsMonoIncr("00011000") == 2;
    mt19937 rng(33);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        if (Solution().minFlipsMonoIncr(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 926" : "FAIL 926") << "\n";
}
