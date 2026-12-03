// LC 1888 Minimum Number of Flips to Make the Binary String Alternating
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minFlips(string s) {
        int n = s.size();
        string t = s + s;                    // every rotation of s is a length-n window of s+s
        // diff = mismatches of the current window against the pattern 0101... (aligned to t's index);
        // mismatches against 1010... are then n - diff
        int diff = 0, best = INT_MAX;
        for (int i = 0; i < 2 * n; i++) {
            diff += (t[i] - '0') != (i % 2);                   // add t[i] to the window
            if (i >= n) diff -= (t[i - n] - '0') != ((i - n) % 2);   // drop t[i-n]
            if (i >= n - 1) best = min({best, diff, n - diff});
        }
        return best;
    }
};
// ---- tests ----
int brute(const string& s) { // try every rotation and both patterns
    int n = s.size(), best = INT_MAX;
    for (int r = 0; r < n; r++) {
        string t = s.substr(r) + s.substr(0, r); int a = 0, b = 0;
        for (int i = 0; i < n; i++) { a += t[i] != "01"[i % 2]; b += t[i] != "10"[i % 2]; }
        best = min({best, a, b});
    }
    return best;
}
int main() {
    bool ok = true;
    vector<string> in = {"111000", "010", "1110"}; vector<int> out = {2, 0, 1};
    for (int i = 0; i < 3; i++) if (Solution().minFlips(in[i]) != out[i]) { ok = false; cout << "FAIL 1888 ex" << i + 1 << "\n"; }
    mt19937 rng(31);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        if (Solution().minFlips(s) != brute(s)) { ok = false; cout << "FAIL 1888 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 1888\n";
}
