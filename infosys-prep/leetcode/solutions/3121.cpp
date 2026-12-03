// LC 3121 Count the Number of Special Characters II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSpecialChars(string word) {
        vector<int> lastLower(26, -1), firstUpper(26, -1);
        for (int i = 0; i < (int)word.size(); i++) {
            char c = word[i];
            if (islower(c)) lastLower[c - 'a'] = i;                       // keep the latest lowercase
            else if (firstUpper[c - 'A'] == -1) firstUpper[c - 'A'] = i;  // keep the earliest uppercase
        }
        int cnt = 0;
        for (int c = 0; c < 26; c++)   // both exist and every lowercase is before the first uppercase
            if (lastLower[c] != -1 && firstUpper[c] != -1 && lastLower[c] < firstUpper[c]) cnt++;
        return cnt;
    }
};
// ---- tests ----
int brute(const string& w) {
    int c = 0;
    for (int ch = 0; ch < 26; ch++) {
        bool hasL = false, hasU = false, bad = false;
        for (char x : w) {
            if (x == 'a' + ch) { hasL = true; if (hasU) bad = true; }
            if (x == 'A' + ch) hasU = true;
        }
        if (hasL && hasU && !bad) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().numberOfSpecialChars("aaAbcBC") == 3;
    ok &= Solution().numberOfSpecialChars("abc") == 0;
    ok &= Solution().numberOfSpecialChars("AbBCab") == 0;
    mt19937 rng(71);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; string s; for (int i = 0; i < n; i++) s += "abcABC"[rng() % 6];
        if (Solution().numberOfSpecialChars(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 3121" : "FAIL 3121") << "\n";
}
