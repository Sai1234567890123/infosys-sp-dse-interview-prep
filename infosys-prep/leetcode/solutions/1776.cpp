// LC 1776 Car Fleet II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<double> getCollisionTimes(vector<vector<int>>& cars) {
        int n = cars.size();
        vector<double> ans(n, -1.0);
        vector<int> st;                       // cars to the right that could still be the first one hit
        for (int i = n - 1; i >= 0; i--) {
            int p = cars[i][0], s = cars[i][1];
            while (!st.empty()) {
                int j = st.back();
                if (s <= cars[j][1]) { st.pop_back(); continue; }          // never catches j (j is as fast)
                double t = (double)(cars[j][0] - p) / (s - cars[j][1]);    // time to catch j if j kept its speed
                if (ans[j] > 0 && t >= ans[j]) { st.pop_back(); continue; } // j merged (slowed) before we arrive
                ans[i] = t; break;
            }
            st.push_back(i);
        }
        return ans;
    }
};
// ---- tests ----
vector<double> sim(vector<vector<int>> cars) {   // event simulation of fleets
    int n = cars.size(); vector<double> ans(n, -1);
    struct F { long double pos, sp; int lo, hi; };
    vector<F> f; for (int i = 0; i < n; i++) f.push_back({(long double)cars[i][0], (long double)cars[i][1], i, i});
    long double now = 0;
    while (true) {
        long double best = -1;
        for (size_t k = 0; k + 1 < f.size(); k++) if (f[k].sp > f[k+1].sp) {
            long double t = (f[k+1].pos - f[k].pos) / (f[k].sp - f[k+1].sp);
            if (best < 0 || t < best) best = t;
        }
        if (best < 0) break;
        for (auto &x : f) x.pos += x.sp * best;
        now += best;
        vector<F> g;
        for (auto &x : f) {
            if (!g.empty() && fabsl(g.back().pos - x.pos) < 1e-9) { ans[g.back().hi] = (double)now; g.back().hi = x.hi; g.back().sp = min(g.back().sp, x.sp); }
            else g.push_back(x);
        }
        f = g;
    }
    return ans;
}
bool close(const vector<double>& a, const vector<double>& b) { if (a.size() != b.size()) return false; for (size_t i = 0; i < a.size(); i++) if (fabs(a[i] - b[i]) > 1e-5) return false; return true; }
int main() {
    bool ok = true;
    vector<vector<int>> c1{{1,2},{2,1},{4,3},{7,2}}, c2{{3,4},{5,4},{6,3},{9,1}};
    ok &= close(Solution().getCollisionTimes(c1), {1,-1,3,-1});
    ok &= close(Solution().getCollisionTimes(c2), {2,1,1.5,-1});
    mt19937 rng(12);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> c; int p = 0;
        for (int i = 0; i < n; i++) { p += 1 + rng() % 5; c.push_back({p, 1 + (int)(rng() % 6)}); }
        if (!close(Solution().getCollisionTimes(c), sim(c))) { ok = false; for (auto &x : c) cout << x[0] << "," << x[1] << " "; cout << "\n"; }
    }
    cout << (ok ? "OK 1776" : "FAIL 1776") << "\n";
}
