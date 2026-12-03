// LC 1456 Maximum Number of Vowels in a Substring of Given Length
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static bool isVowel(char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; }
public:
    int maxVowels(string s, int k) {
        int cnt = 0, best = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            cnt += isVowel(s[i]);                    // character entering the window
            if (i >= k) cnt -= isVowel(s[i - k]);    // character leaving the window
            if (i >= k - 1) best = max(best, cnt);   // window s[i-k+1..i] is full
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s, int k) {
    int best = 0;
    for (int i = 0; i + k <= (int)s.size(); i++) { int c = 0; for (int j = i; j < i + k; j++) c += string("aeiou").find(s[j]) != string::npos; best = max(best, c); }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](string s, int k, int exp) {
        int got = Solution().maxVowels(s, k);
        if (got != exp) { ok = false; cout << "FAIL 1456 got " << got << " exp " << exp << "\n"; }
    };
    chk("abciiidef", 3, 3); chk("aeiou", 2, 2); chk("leetcode", 3, 2);
    mt19937 rng(107);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; string s; for (int i = 0; i < n; i++) s += "abeixu"[rng() % 6];
        int k = 1 + rng() % n;
        chk(s, k, brute(s, k));
    }
    cout << (ok ? "OK 1456" : "FAIL 1456") << "\n";
}
