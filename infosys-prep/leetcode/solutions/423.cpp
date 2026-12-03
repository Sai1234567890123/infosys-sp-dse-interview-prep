// LC 423 Reconstruct Original Digits from English
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string originalDigits(string s) {
        int c[26] = {0};
        for (char ch : s) c[ch - 'a']++;
        int d[10];
        // letters that appear in only one digit word
        d[0] = c['z' - 'a'];                    // zero
        d[2] = c['w' - 'a'];                    // two
        d[4] = c['u' - 'a'];                    // four
        d[6] = c['x' - 'a'];                    // six
        d[8] = c['g' - 'a'];                    // eight
        // letters that become unique once the digits above are removed
        d[1] = c['o' - 'a'] - d[0] - d[2] - d[4];   // o: zero two four one
        d[3] = c['h' - 'a'] - d[8];                 // h: eight three
        d[5] = c['f' - 'a'] - d[4];                 // f: four five
        d[7] = c['s' - 'a'] - d[6];                 // s: six seven
        d[9] = c['i' - 'a'] - d[5] - d[6] - d[8];   // i: five six eight nine
        string out;
        for (int k = 0; k < 10; k++) out += string(d[k], char('0' + k));
        return out;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().originalDigits("owoztneoer") == "012";
    ok &= Solution().originalDigits("fviefuro") == "45";
    const string words[] = {"zero","one","two","three","four","five","six","seven","eight","nine"};
    mt19937 rng(423);
    for (int it = 0; it < 500 && ok; it++) {   // build a shuffled string from random digits, expect the sorted digits back
        int k = 1 + rng() % 15; string digits, s;
        for (int i = 0; i < k; i++) { int x = rng() % 10; digits += char('0' + x); s += words[x]; }
        shuffle(s.begin(), s.end(), rng); sort(digits.begin(), digits.end());
        if (Solution().originalDigits(s) != digits) { ok = false; cout << "FAIL 423 brute\n"; }
    }
    cout << (ok ? "OK 423" : "FAIL 423") << "\n";
}
