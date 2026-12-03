// LC 3468 Find the Number of Copy Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countArrays(vector<int>& original, vector<vector<int>>& bounds) {
        // Equal differences mean copy[i] = copy[0] + (original[i] - original[0]),
        // so every choice is fixed by copy[0]. Each bound gives an interval for copy[0].
        long long lo = LLONG_MIN, hi = LLONG_MAX;
        for (int i = 0; i < (int)original.size(); i++) {
            long long d = (long long)original[i] - original[0];
            lo = max(lo, bounds[i][0] - d);
            hi = min(hi, bounds[i][1] - d);
        }
        return hi >= lo ? (int)(hi - lo + 1) : 0;   // size of the intersection
    }
};
// ---- tests ----
int brute(const vector<int>& o, const vector<vector<int>>& b) {
    int c = 0;
    for (int c0 = -60; c0 <= 60; c0++) {
        bool good = true;
        for (int i = 0; i < (int)o.size(); i++) { int v = c0 + o[i] - o[0]; if (v < b[i][0] || v > b[i][1]) good = false; }
        c += good;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> o{1,2,3,4}; vector<vector<int>> b{{1,2},{2,3},{3,4},{4,5}}; ok &= Solution().countArrays(o, b) == 2; }
    { vector<int> o{1,2,3,4}; vector<vector<int>> b{{1,10},{2,9},{3,8},{4,7}}; ok &= Solution().countArrays(o, b) == 4; }
    { vector<int> o{1,2,1,2}; vector<vector<int>> b{{1,1},{2,3},{3,3},{2,3}}; ok &= Solution().countArrays(o, b) == 0; }
    mt19937 rng(29);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 5; vector<int> o(n); vector<vector<int>> b(n);
        for (auto &x : o) x = 1 + rng() % 10;
        for (auto &v : b) { int u = 1 + rng() % 15, w = u + rng() % 10; v = {u, w}; }
        if (Solution().countArrays(o, b) != brute(o, b)) ok = false;
    }
    cout << (ok ? "OK 3468" : "FAIL 3468") << "\n";
}
