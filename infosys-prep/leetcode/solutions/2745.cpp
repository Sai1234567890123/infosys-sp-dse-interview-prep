// LC 2745 Construct the Longest New String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestString(int x, int y, int z) {
        // AA and BB must alternate (AA AA or BB BB would create AAA/BBB), so we use min(x,y) pairs
        // plus one extra of the more common kind. All AB strings fit in a row (ABAB...) before an AA
        // or after a BB, so every AB is always usable. Each string has length 2.
        int pairs = min(x, y);
        int extra = (x != y) ? 1 : 0;
        return 2 * (2 * pairs + extra + z);
    }
};
// ---- tests ----
map<tuple<int,int,int,string>, int> memo;
// tail = last two characters built so far; checks AAA/BBB on the real characters
int go(int x, int y, int z, const string& tail) {
    auto key = make_tuple(x, y, z, tail);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    int r = 0;
    const string piece[3] = {"AA", "BB", "AB"}; int left[3] = {x, y, z};
    for (int p = 0; p < 3; p++) if (left[p]) {
        string t = tail + piece[p];
        if (t.find("AAA") != string::npos || t.find("BBB") != string::npos) continue;
        r = max(r, 2 + go(x - (p == 0), y - (p == 1), z - (p == 2), t.substr(t.size() - 2)));
    }
    return memo[key] = r;
}
int main() {
    bool ok = true;
    ok &= Solution().longestString(2, 5, 1) == 12;
    ok &= Solution().longestString(3, 2, 2) == 14;
    if (!ok) cout << "FAIL 2745 example\n";
    for (int x = 1; x <= 7 && ok; x++) for (int y = 1; y <= 7 && ok; y++) for (int z = 1; z <= 7 && ok; z++)
        if (Solution().longestString(x, y, z) != go(x, y, z, "")) { ok = false; cout << "FAIL 2745 brute\n"; }
    if (ok) cout << "OK 2745\n";
}
