// LC 3454 Separate Squares II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<long long> xs;            // sorted distinct x coordinates
    vector<int> cnt;                 // how many squares fully cover this node's x-range
    vector<long long> len;           // covered length inside this node's x-range
    void update(int node, int l, int r, int ql, int qr, int v) {   // node covers xs[l]..xs[r]
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) cnt[node] += v;
        else {
            int m = (l + r) / 2;
            update(2*node, l, m, ql, qr, v);
            update(2*node+1, m, r, ql, qr, v);
        }
        if (cnt[node] > 0) len[node] = xs[r] - xs[l];            // fully covered
        else if (r - l == 1) len[node] = 0;
        else len[node] = len[2*node] + len[2*node+1];
    }
public:
    double separateSquares(vector<vector<int>>& squares) {
        vector<array<long long,4>> ev;                   // (y, +1/-1, x1, x2)
        for (auto &s : squares) {
            long long x = s[0], y = s[1], l = s[2];
            ev.push_back({y, 1, x, x + l});
            ev.push_back({y + l, -1, x, x + l});
            xs.push_back(x); xs.push_back(x + l);
        }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ev.begin(), ev.end());
        int k = xs.size();
        cnt.assign(4 * k, 0); len.assign(4 * k, 0);
        // pass 1: sweep y, record each horizontal strip (bottom y, height, covered width)
        vector<array<long long,3>> strips;
        long long total = 0;
        for (size_t i = 0; i < ev.size(); i++) {
            if (i > 0 && ev[i][0] > ev[i-1][0]) {
                long long dy = ev[i][0] - ev[i-1][0], w = len[1];
                strips.push_back({ev[i-1][0], dy, w});
                total += dy * w;                         // union area of this strip
            }
            int a = lower_bound(xs.begin(), xs.end(), ev[i][2]) - xs.begin();
            int b = lower_bound(xs.begin(), xs.end(), ev[i][3]) - xs.begin();
            update(1, 0, k - 1, a, b, (int)ev[i][1]);
        }
        // pass 2: walk the strips until half the union area is below
        double half = total / 2.0, below = 0;
        for (auto &st : strips) {
            if (below + (double)st[1] * st[2] >= half) return st[0] + (half - below) / st[2];
            below += (double)st[1] * st[2];
        }
        return ev.back()[0];
    }
};
// ---- tests ----
double brute(vector<vector<int>>& sq) {   // unit cells on a small grid (coords < 20)
    const int G = 20; vector<int> width(G, 0);
    vector<vector<int>> cov(G, vector<int>(G, 0));
    for (auto &s : sq) for (int y = s[1]; y < s[1] + s[2]; y++) for (int x = s[0]; x < s[0] + s[2]; x++) cov[y][x] = 1;
    double tot = 0; for (int y = 0; y < G; y++) { for (int x = 0; x < G; x++) width[y] += cov[y][x]; tot += width[y]; }
    double below = 0;
    for (int y = 0; y < G; y++) { if (width[y] && below + width[y] >= tot / 2) return y + (tot / 2 - below) / width[y]; below += width[y]; }
    return -1;
}
int main() {
    bool ok = true;
    vector<vector<int>> a{{0,0,1},{2,2,1}}, b{{0,0,2},{1,1,1}};
    ok &= fabs(Solution().separateSquares(a) - 1.0) < 1e-5;
    ok &= fabs(Solution().separateSquares(b) - 1.0) < 1e-5;
    mt19937 rng(5);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> sq(n);
        for (auto &s : sq) s = {(int)(rng() % 10), (int)(rng() % 10), 1 + (int)(rng() % 8)};
        double x = Solution().separateSquares(sq), y = brute(sq);
        if (fabs(x - y) > 1e-5) { ok = false; cout << x << " vs " << y << "\n"; }
    }
    cout << (ok ? "OK 3454" : "FAIL 3454") << "\n";
}
