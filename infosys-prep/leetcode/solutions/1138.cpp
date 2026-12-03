// LC 1138 Alphabet Board Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string alphabetBoardPath(string target) {
        string path;
        int r = 0, c = 0;
        for (char ch : target) {
            int nr = (ch - 'a') / 5, nc = (ch - 'a') % 5;
            // Order matters because of 'z' at (5,0): go Up and Left first, then Down and Right.
            // Leaving 'z' needs U before R; reaching 'z' needs L before D.
            while (r > nr) { path += 'U'; r--; }
            while (c > nc) { path += 'L'; c--; }
            while (r < nr) { path += 'D'; r++; }
            while (c < nc) { path += 'R'; c++; }
            path += '!';
        }
        return path;
    }
};
// ---- tests ----
// valid = stays on the board, spells target, and has the minimum length (sum of Manhattan distances + |target|)
bool valid(const string& t, const string& p) {
    int r = 0, c = 0; string out; long long need = 0;
    { int pr = 0, pc = 0; for (char ch : t) { int nr = (ch - 'a') / 5, nc = (ch - 'a') % 5; need += abs(nr - pr) + abs(nc - pc) + 1; pr = nr; pc = nc; } }
    for (char m : p) {
        if (m == 'U') r--; else if (m == 'D') r++; else if (m == 'L') c--; else if (m == 'R') c++;
        else if (m == '!') { out += char('a' + r * 5 + c); continue; } else return false;
        if (r < 0 || c < 0 || c > 4 || r > 5 || (r == 5 && c != 0)) return false;
    }
    return out == t && (long long)p.size() == need;
}
int main() {
    bool ok = true;
    ok &= valid("leet", Solution().alphabetBoardPath("leet")) && Solution().alphabetBoardPath("leet") == "DDR!UURRR!!DDD!";
    ok &= valid("code", Solution().alphabetBoardPath("code")) && Solution().alphabetBoardPath("code") == "RR!DDRR!UUL!R!";
    mt19937 rng(73);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; string t; for (int i = 0; i < n; i++) t += char('a' + (rng() % 3 == 0 ? 25 : rng() % 26));
        if (!valid(t, Solution().alphabetBoardPath(t))) ok = false;
    }
    cout << (ok ? "OK 1138" : "FAIL 1138") << "\n";
}
