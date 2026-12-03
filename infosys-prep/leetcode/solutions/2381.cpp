// LC 2381 Shifting Letters II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shiftingLetters(string s, vector<vector<int>>& shifts) {
        int n = s.size();
        vector<int> diff(n + 1, 0);   // difference array: +d at start, -d after end
        for (auto& sh : shifts) {
            int d = sh[2] == 1 ? 1 : -1;
            diff[sh[0]] += d;
            diff[sh[1] + 1] -= d;
        }
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];                                  // net shift at position i
            int sh = ((run % 26) + 26) % 26;                 // normalise negatives
            s[i] = 'a' + (s[i] - 'a' + sh) % 26;
        }
        return s;
    }
};
// ---- tests ----
string brute(string s, const vector<vector<int>>& sh) {
    for (auto& x : sh) for (int i = x[0]; i <= x[1]; i++) s[i] = 'a' + (s[i] - 'a' + (x[2] ? 1 : 25)) % 26;
    return s;
}
int main() {
    bool ok = true;
    { vector<vector<int>> sh{{0,1,0},{1,2,1},{0,2,1}}; ok &= Solution().shiftingLetters("abc", sh) == "ace"; }
    { vector<vector<int>> sh{{0,0,0},{1,1,1}}; ok &= Solution().shiftingLetters("dztz", sh) == "catz"; }
    if (!ok) { cout << "FAIL 2381 examples\n"; return 0; }
    mt19937 rng(131);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 26;
        int q = 1 + rng() % 60; vector<vector<int>> sh;
        for (int i = 0; i < q; i++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); sh.push_back({a, b, (int)(rng() % 2)}); }
        if (Solution().shiftingLetters(s, sh) != brute(s, sh)) { ok = false; break; }
    }
    cout << (ok ? "OK 2381" : "FAIL 2381 brute") << "\n";
}
