// LC 822 Card Flipping Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int flipgame(vector<int>& fronts, vector<int>& backs) {
        unordered_set<int> bad;                  // value on both sides of one card: always face up
        for (int i = 0; i < (int)fronts.size(); i++)
            if (fronts[i] == backs[i]) bad.insert(fronts[i]);
        int best = INT_MAX;
        for (int i = 0; i < (int)fronts.size(); i++) {
            if (!bad.count(fronts[i])) best = min(best, fronts[i]);
            if (!bad.count(backs[i])) best = min(best, backs[i]);
        }
        return best == INT_MAX ? 0 : best;
    }
};
// ---- tests ----
int brute(const vector<int>& f, const vector<int>& b) {
    int n = f.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        set<int> up; for (int i = 0; i < n; i++) up.insert(m >> i & 1 ? b[i] : f[i]);
        for (int i = 0; i < n; i++) { int down = m >> i & 1 ? f[i] : b[i]; if (!up.count(down)) best = min(best, down); }
    }
    return best == INT_MAX ? 0 : best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> f = {1,2,4,4,7}, b = {1,3,4,1,3};
    ok &= sol.flipgame(f, b) == 2;
    vector<int> f2 = {1}, b2 = {1};
    ok &= sol.flipgame(f2, b2) == 0;
    mt19937 rng(13);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 7 + 1; vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) { x[i] = rng() % 5 + 1; y[i] = rng() % 5 + 1; }
        if (sol.flipgame(x, y) != brute(x, y)) ok = false;
    }
    puts(ok ? "OK 822" : "FAIL 822");
}
