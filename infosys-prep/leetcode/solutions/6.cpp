// LC 6 Zigzag Conversion
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1) return s;                  // no zigzag possible
        vector<string> rows(numRows);
        int r = 0, dir = 1;
        for (char c : s) {
            rows[r] += c;
            if (r == 0) dir = 1;                     // bounce at the top
            else if (r == numRows - 1) dir = -1;     // bounce at the bottom
            r += dir;
        }
        string ans;
        for (auto& row : rows) ans += row;
        return ans;
    }
};
// ---- tests ----
string brute(string s, int R) {   // draw on a 2D grid, then read row by row
    int n = s.size(); vector<string> g(R, string(n, ' '));
    int r = 0, c = 0;
    for (int i = 0; i < n; i++) {
        g[r][c] = s[i];
        if (R == 1) c++;
        else if (c % (R - 1) == 0 && r < R - 1) r++;
        else { r--; c++; }
    }
    string o; for (auto& row : g) for (char ch : row) if (ch != ' ') o += ch; return o;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.convert("PAYPALISHIRING", 3) == "PAHNAPLSIIGYIR";
    ok &= sol.convert("PAYPALISHIRING", 4) == "PINALSIGYAHRPI";
    ok &= sol.convert("A", 1) == "A";
    mt19937 rng(6);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 20 + 1, R = rng() % 6 + 1; string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 26;
        if (sol.convert(s, R) != brute(s, R)) { ok = false; cout << "FAIL 6 " << s << " " << R << "\n"; }
    }
    puts(ok ? "OK 6" : "FAIL 6");
}
