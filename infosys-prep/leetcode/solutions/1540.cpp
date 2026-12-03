// LC 1540 Can Convert String in K Moves
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canConvertString(string s, string t, int k) {
        if (s.size() != t.size()) return false;
        int used[26] = {0};                      // used[d]: how many indices already need a shift of d (mod 26)
        for (int i = 0; i < (int)s.size(); i++) {
            int d = (t[i] - s[i] + 26) % 26;
            if (d == 0) continue;
            // moves giving shift d are d, d+26, d+52, ...; this index takes the next unused one
            long long move = d + 26LL * used[d];
            if (move > k) return false;
            used[d]++;
        }
        return true;
    }
};
// ---- tests ----
bool brute(const string& s, const string& t, int k) {
    if (s.size() != t.size()) return false;
    vector<int> need; for (int i = 0; i < (int)s.size(); i++) { int d = (t[i] - s[i] + 26) % 26; if (d) need.push_back(d); }
    vector<bool> usedMove(k + 1, false);
    function<bool(int)> go = [&](int i) {                  // assign a distinct move number to each index
        if (i == (int)need.size()) return true;
        for (int m = 1; m <= k; m++) if (!usedMove[m] && m % 26 == need[i]) {
            usedMove[m] = true; if (go(i + 1)) return true; usedMove[m] = false;
        }
        return false;
    };
    return go(0);
}
int main() {
    bool ok = true;
    ok &= Solution().canConvertString("input", "ouput", 9) == true;
    ok &= Solution().canConvertString("abc", "bcd", 10) == false;
    ok &= Solution().canConvertString("aab", "bbb", 27) == true;
    ok &= Solution().canConvertString("ab", "abc", 100) == false;
    mt19937 rng(16);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5; string s(n, 'a'), t(n, 'a');
        for (auto& c : s) c = 'a' + rng() % 3;
        for (auto& c : t) c = 'a' + rng() % 3;
        int k = rng() % 60;
        if (Solution().canConvertString(s, t, k) != brute(s, t, k)) ok = false;
    }
    cout << (ok ? "OK 1540" : "FAIL 1540") << "\n";
}
