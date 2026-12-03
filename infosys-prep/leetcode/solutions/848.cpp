// LC 848 Shifting Letters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shiftingLetters(string s, vector<int>& shifts) {
        // letter i is shifted by shifts[i] + shifts[i+1] + ... (every prefix that covers it)
        long long suffix = 0;
        for (int i = (int)s.size() - 1; i >= 0; i--) {
            suffix = (suffix + shifts[i]) % 26;           // keep it small: only the value mod 26 matters
            s[i] = 'a' + (s[i] - 'a' + suffix) % 26;
        }
        return s;
    }
};
// ---- tests ----
string brute(string s, const vector<int>& sh) {
    for (size_t i = 0; i < sh.size(); i++) for (size_t j = 0; j <= i; j++) s[j] = 'a' + (s[j] - 'a' + sh[i] % 26) % 26;
    return s;
}
int main() {
    bool ok = true;
    { vector<int> sh{3,5,9}; ok &= Solution().shiftingLetters("abc", sh) == "rpl"; }
    { vector<int> sh{1,2,3}; ok &= Solution().shiftingLetters("aaa", sh) == "gfd"; }
    mt19937 rng(39);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; string s; vector<int> sh(n);
        for (int i = 0; i < n; i++) { s += char('a' + rng() % 26); sh[i] = rng() % 1000000001; }
        if (Solution().shiftingLetters(s, sh) != brute(s, sh)) ok = false;
    }
    cout << (ok ? "OK 848" : "FAIL 848") << "\n";
}
