// LC 2028 Find Missing Observations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> missingRolls(vector<int>& rolls, int mean, int n) {
        int m = rolls.size();
        long long known = accumulate(rolls.begin(), rolls.end(), 0LL);
        long long need = (long long)mean * (n + m) - known;   // sum the n missing dice must make
        if (need < n || need > 6LL * n) return {};            // each die shows 1..6
        vector<int> res(n, need / n);                         // spread evenly,
        for (int i = 0; i < need % n; i++) res[i]++;          // then hand out the remainder
        return res;
    }
};
// ---- tests ----
bool valid(vector<int> &rolls, int mean, int n, vector<int> res) {
    if ((int)res.size() != n) return false;
    long long s = accumulate(rolls.begin(), rolls.end(), 0LL);
    for (int x : res) { if (x < 1 || x > 6) return false; s += x; }
    return s == (long long)mean * (n + (int)rolls.size());
}
int main() {
    bool ok = true; Solution s;
    { vector<int> r{3,2,4,3}; if (!valid(r, 4, 2, s.missingRolls(r, 4, 2))) ok = false; }
    { vector<int> r{1,5,6}; if (!valid(r, 3, 4, s.missingRolls(r, 3, 4))) ok = false; }
    { vector<int> r{1,2,3,4}; if (!s.missingRolls(r, 6, 4).empty()) ok = false; }
    mt19937 rng(34);
    for (int t = 0; t < 500 && ok; t++) {
        int m = rng() % 5 + 1, n = rng() % 4 + 1, mean = rng() % 6 + 1; vector<int> r(m); for (auto &x : r) x = rng() % 6 + 1;
        bool possible = false; int total = 1; for (int i = 0; i < n; i++) total *= 6;
        for (int code = 0; code < total && !possible; code++) { vector<int> v; int c = code; for (int i = 0; i < n; i++) { v.push_back(c % 6 + 1); c /= 6; } if (valid(r, mean, n, v)) possible = true; }
        auto res = s.missingRolls(r, mean, n);
        if (possible ? !valid(r, mean, n, res) : !res.empty()) ok = false;
    }
    puts(ok ? "OK 2028" : "FAIL 2028");
}
