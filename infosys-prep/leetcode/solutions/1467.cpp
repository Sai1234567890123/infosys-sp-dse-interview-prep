// LC 1467 Probability of a Two Boxes Having The Same Number of Distinct Balls
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> balls;
    int k, half;
    double C[50][50];
    double good = 0;
    // choose how many balls x of colour i go to box 1; weight = product of C(balls[i], x)
    void dfs(int i, int cnt1, int distinct1, int distinct2, double ways) {
        if (cnt1 > half) return;
        if (i == k) {
            if (cnt1 == half && distinct1 == distinct2) good += ways;
            return;
        }
        for (int x = 0; x <= balls[i]; x++)
            dfs(i + 1, cnt1 + x, distinct1 + (x > 0), distinct2 + (x < balls[i]), ways * C[balls[i]][x]);
    }
public:
    double getProbability(vector<int>& balls) {
        this->balls = balls; k = balls.size();
        int total = accumulate(balls.begin(), balls.end(), 0);
        half = total / 2;
        for (int i = 0; i < 50; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = C[i - 1][j - 1] + (j < i ? C[i - 1][j] : 0); }
        dfs(0, 0, 0, 0, 1.0);
        return good / C[total][half];   // all ways to pick which half of the balls go to box 1
    }
};
// ---- tests ----
double brute(vector<int>& b) {
    vector<int> s; for (int i = 0; i < (int)b.size(); i++) for (int j = 0; j < b[i]; j++) s.push_back(i);
    int n = s.size() / 2; long long all = 0, g = 0;
    do { set<int> x(s.begin(), s.begin() + n), y(s.begin() + n, s.end()); all++; g += x.size() == y.size(); } while (next_permutation(s.begin(), s.end()));
    return (double)g / all;
}
int main() {
    bool ok = true;
    { vector<int> b{1,1}; ok &= fabs(Solution().getProbability(b) - 1.0) < 1e-5; }
    { vector<int> b{2,1,1}; ok &= fabs(Solution().getProbability(b) - 0.66667) < 1e-5; }
    { vector<int> b{1,2,1,2}; ok &= fabs(Solution().getProbability(b) - 0.6) < 1e-5; }
    if (!ok) cout << "FAIL 1467 examples\n";
    mt19937 rng(1467);
    for (int it = 0; it < 300 && ok; it++) {
        int k = 1 + rng() % 4; vector<int> b(k); int t = 0; for (auto& x : b) { x = 1 + rng() % 3; t += x; }
        if (t % 2) b[0]++;
        if (accumulate(b.begin(), b.end(), 0) > 10) continue;
        if (fabs(Solution().getProbability(b) - brute(b)) > 1e-9) { ok = false; cout << "FAIL 1467 brute\n"; }
    }
    cout << (ok ? "OK 1467" : "FAIL 1467") << "\n";
}
