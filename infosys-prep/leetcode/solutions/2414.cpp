// LC 2414 Length of the Longest Alphabetical Continuous Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestContinuousSubstring(string s) {
        int best = 1, cur = 1;
        for (size_t i = 1; i < s.size(); i++) {
            cur = (s[i] == s[i - 1] + 1) ? cur + 1 : 1;   // extend run if next letter, else restart
            best = max(best, cur);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    if (Solution().longestContinuousSubstring("abacaba") != 2) { ok = false; cout << "FAIL 2414 ex1\n"; }
    if (Solution().longestContinuousSubstring("abcde") != 5) { ok = false; cout << "FAIL 2414 ex2\n"; }
    if (ok) cout << "OK 2414\n";
}
