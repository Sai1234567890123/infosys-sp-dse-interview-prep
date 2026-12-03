// LC 880 Decoded String at Index
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string decodeAtIndex(string s, int k) {
        long long size = 0;                       // length of the decoded tape after each character
        for (char c : s) {
            if (isdigit(c)) size *= c - '0';
            else size++;
        }
        long long K = k;
        for (int i = (int)s.size() - 1; i >= 0; i--) {   // undo the decoding from the end
            char c = s[i];
            K %= size;                            // tape is a repetition of a block of length size
            if (K == 0 && isalpha(c)) return string(1, c);   // position size of this block = this letter
            if (isdigit(c)) size /= c - '0';      // go back to the block before repetition
            else size--;                          // drop this letter
        }
        return "";
    }
};
// ---- tests ----
string brute(const string& s, int k) {
    string t; for (char c : s) { if (isdigit(c)) { string u = t; for (int i = 1; i < c - '0'; i++) t += u; } else t += c; if ((int)t.size() >= k) break; }
    return string(1, t[k - 1]);
}
int main() {
    bool ok = true;
    ok &= Solution().decodeAtIndex("leet2code3", 10) == "o";
    ok &= Solution().decodeAtIndex("ha22", 5) == "h";
    ok &= Solution().decodeAtIndex("a2345678999999999999999", 1) == "a";
    if (!ok) { cout << "FAIL 880 examples\n"; return 0; }
    mt19937 rng(73);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 8; string s; s += char('a' + rng() % 3);
        for (int i = 1; i < n; i++) s += (rng() % 3 == 0) ? char('2' + rng() % 3) : char('a' + rng() % 3);
        long long len = 0; for (char c : s) len = isdigit(c) ? len * (c - '0') : len + 1;
        int k = 1 + rng() % len;
        if (Solution().decodeAtIndex(s, k) != brute(s, k)) { cout << "FAIL 880 brute " << s << " " << k << "\n"; return 0; }
    }
    cout << "OK 880\n";
}
