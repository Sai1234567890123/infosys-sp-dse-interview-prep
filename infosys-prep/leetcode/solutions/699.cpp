// LC 699 Falling Squares
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> fallingSquares(vector<vector<int>>& positions) {
        int n = positions.size();
        vector<int> top(n), ans(n);          // top[i] = height of the top edge of square i
        int best = 0;
        for (int i = 0; i < n; i++) {
            int l = positions[i][0], r = l + positions[i][1];   // covers [l, r)
            int base = 0;
            for (int j = 0; j < i; j++) {
                int l2 = positions[j][0], r2 = l2 + positions[j][1];
                if (l < r2 && l2 < r) base = max(base, top[j]); // real overlap, not just touching
            }
            top[i] = base + positions[i][1];
            best = max(best, top[i]);
            ans[i] = best;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>>& p) {   // height per unit cell
    vector<int> h(64, 0), out; int best = 0;
    for (auto& s : p) { int mx = 0; for (int x = s[0]; x < s[0] + s[1]; x++) mx = max(mx, h[x]);
        for (int x = s[0]; x < s[0] + s[1]; x++) h[x] = mx + s[1];
        best = max(best, mx + s[1]); out.push_back(best); }
    return out;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,2},{2,3},{6,1}}, b = {{100,100},{200,100}};
    ok &= sol.fallingSquares(a) == vector<int>({2,5,5});
    ok &= sol.fallingSquares(b) == vector<int>({100,100});
    mt19937 rng(699);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> p; for (int i = 0; i < n; i++) p.push_back({(int)(rng() % 20 + 1), (int)(rng() % 6 + 1)});
        if (sol.fallingSquares(p) != brute(p)) ok = false;
    }
    puts(ok ? "OK 699" : "FAIL 699");
}
