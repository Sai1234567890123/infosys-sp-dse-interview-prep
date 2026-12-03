// LC 1996 The Number of Weak Characters in the Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfWeakCharacters(vector<vector<int>>& properties) {
        // attack descending; for equal attack, defense ascending so equals never beat each other
        sort(properties.begin(), properties.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] > b[0] : a[1] < b[1];
        });
        int maxDef = 0, weak = 0;
        for (auto& p : properties) {
            if (p[1] < maxDef) weak++;      // someone seen earlier has larger attack and defense
            maxDef = max(maxDef, p[1]);
        }
        return weak;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& p) {
    int c = 0;
    for (auto& a : p) { bool w = false; for (auto& b : p) if (b[0] > a[0] && b[1] > a[1]) w = true; c += w; }
    return c;
}
int main() {
    bool ok = true;
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{5,5},{6,3},{3,6}}, 0}, {{{2,2},{3,3}}, 1}, {{{1,5},{10,4},{4,3}}, 1}};
    for (auto& [p, exp] : tests) {
        int got = Solution().numberOfWeakCharacters(p);
        if (got != exp) { ok = false; cout << "FAIL 1996 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(1996);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 2; vector<vector<int>> p(n, vector<int>(2));
        for (auto& x : p) { x[0] = rng() % 4 + 1; x[1] = rng() % 4 + 1; }
        int b = brute(p), g = Solution().numberOfWeakCharacters(p);
        if (g != b) { ok = false; cout << "FAIL 1996 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 1996\n";
}
