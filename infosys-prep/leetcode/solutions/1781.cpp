// LC 1781 Sum of Beauty of All Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int beautySum(string s) {
        int n = s.size(), total = 0;
        for (int i = 0; i < n; i++) {
            int freq[26] = {0};
            for (int j = i; j < n; j++) {            // extend s[i..j] one char at a time
                freq[s[j] - 'a']++;
                int mx = 0, mn = INT_MAX;
                for (int f : freq)
                    if (f > 0) { mx = max(mx, f); mn = min(mn, f); }   // ignore absent letters
                total += mx - mn;
            }
        }
        return total;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), t = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        map<char, int> m; for (int k = i; k <= j; k++) m[s[k]]++;
        int mx = 0, mn = INT_MAX; for (auto& [c, f] : m) { mx = max(mx, f); mn = min(mn, f); }
        t += mx - mn;
    }
    return t;
}
int main() {
    bool ok = true;
    ok &= Solution().beautySum("aabcb") == 5;
    ok &= Solution().beautySum("aabcbaa") == 17;
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 14; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        if (Solution().beautySum(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 1781" : "FAIL 1781") << "\n";
}
