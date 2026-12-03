// LC 1542 Find Longest Awesome Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestAwesome(string s) {
        // mask bit d = parity of digit d's count in the prefix; a substring can be rearranged
        // into a palindrome iff at most one digit has odd count, i.e. the two prefix masks
        // differ in at most one bit
        vector<int> first(1 << 10, INT_MAX);             // first prefix index with this mask
        first[0] = -1;                                   // empty prefix
        int mask = 0, ans = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            mask ^= 1 << (s[i] - '0');
            if (first[mask] != INT_MAX) ans = max(ans, i - first[mask]);          // all counts even
            for (int d = 0; d < 10; d++) {
                int other = mask ^ (1 << d);                                       // digit d is odd
                if (first[other] != INT_MAX) ans = max(ans, i - first[other]);
            }
            if (first[mask] == INT_MAX) first[mask] = i;  // keep the earliest for the longest window
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) { int cnt[10] = {0}; for (int j = i; j < n; j++) { cnt[s[j] - '0']++; int odd = 0; for (int d = 0; d < 10; d++) odd += cnt[d] & 1; if (odd <= 1) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().longestAwesome("3242415") == 5;
    ok &= Solution().longestAwesome("12345678") == 1;
    ok &= Solution().longestAwesome("213123") == 6;
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 20, D = 1 + rng() % 10; string s(n, '0'); for (auto& c : s) c = '0' + rng() % D;
        if (Solution().longestAwesome(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1542" : "FAIL 1542") << "\n";
}
