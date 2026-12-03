// LC 2125 Number of Laser Beams in a Bank
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfBeams(vector<string>& bank) {
        int prev = 0, total = 0;               // prev = devices on the last non-empty row
        for (auto& row : bank) {
            int cur = count(row.begin(), row.end(), '1');
            if (cur == 0) continue;            // empty rows let beams pass straight through
            total += prev * cur;               // every device here pairs with every device on prev row
            prev = cur;
        }
        return total;
    }
};
// ---- tests ----
int brute(const vector<string>& b) {
    int m = b.size(), n = b[0].size(), c = 0;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1 + 1; r2 < m; r2++) {
        bool clear = true; for (int r = r1 + 1; r < r2; r++) if (b[r].find('1') != string::npos) clear = false;
        if (!clear) continue;
        for (int a = 0; a < n; a++) for (int d = 0; d < n; d++) if (b[r1][a] == '1' && b[r2][d] == '1') c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<string> b{"011001","000000","010100","001000"}; ok &= Solution().numberOfBeams(b) == 8; }
    { vector<string> b{"000","111","000"}; ok &= Solution().numberOfBeams(b) == 0; }
    mt19937 rng(67);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<string> b(m, string(n, '0'));
        for (auto &r : b) for (auto &ch : r) if (rng() % 3 == 0) ch = '1';
        if (Solution().numberOfBeams(b) != brute(b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2125" : "FAIL 2125") << "\n";
}
