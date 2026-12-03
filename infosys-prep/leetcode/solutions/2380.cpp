// LC 2380 Time Needed to Rearrange a Binary String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int secondsToRemoveOccurrences(string s) {
        int zeros = 0, t = 0;
        for (char c : s) {
            if (c == '0') zeros++;
            else if (zeros > 0) t = max(t + 1, zeros);  // this 1 must pass all zeros, and can finish
                                                         // at least 1 second after the previous 1 (it may get blocked)
        }
        return t;
    }
};
// ---- tests ----
int brute(string s) {
    int t = 0;
    while (s.find("01") != string::npos) {
        for (size_t i = 0; i + 1 < s.size(); i++) if (s[i] == '0' && s[i + 1] == '1') { swap(s[i], s[i + 1]); i++; }
        t++;
    }
    return t;
}
int main() {
    bool ok = true;
    if (Solution().secondsToRemoveOccurrences("0110101") != 4) { ok = false; cout << "FAIL 2380 ex1\n"; }
    if (Solution().secondsToRemoveOccurrences("11100") != 0) { ok = false; cout << "FAIL 2380 ex2\n"; }
    mt19937 rng(7);
    for (int t = 0; t < 1000 && ok; t++) {
        int n = rng() % 15 + 1; string s;
        for (int i = 0; i < n; i++) s += char('0' + rng() % 2);
        if (brute(s) != Solution().secondsToRemoveOccurrences(s)) { ok = false; cout << "FAIL 2380 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 2380\n";
}
