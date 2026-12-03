// LC 2311 Longest Binary Subsequence Less Than or Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubsequence(string s, int k) {
        int n = s.size(), len = 0;
        long long val = 0;
        // every '0' can always be kept (leading zeros add no value);
        // take '1's greedily from the right, where they are cheapest
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] == '0') { len++; continue; }
            if (len < 31 && val + (1LL << len) <= k) { // this '1' lands at bit position len (len chars already to its right)
                val += 1LL << len;
                len++;
            }
        }
        return len;
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int n = s.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) { long long v = 0; bool big = false; int L = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { v = v * 2 + (s[i] - '0'); L++; if (v > k) big = true; }
        if (!big) best = max(best, L); }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().longestSubsequence("1001010", 5) != 5) { ok = false; cout << "FAIL 2311 ex1\n"; }
    if (Solution().longestSubsequence("00101001", 1) != 6) { ok = false; cout << "FAIL 2311 ex2\n"; }
    mt19937 rng(16);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % 60 + 1; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 2);
        if (Solution().longestSubsequence(s, k) != brute(s, k)) { ok = false; cout << "FAIL 2311 brute\n"; }
    }
    if (ok) cout << "OK 2311\n";
}
