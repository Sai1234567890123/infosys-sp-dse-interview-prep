// LC 3245 Alternating Groups III
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    vector<long long> bc, bs;                    // BIT over run length: count and sum of lengths
    void add(int len, int sign) {
        if (len <= 0) return;
        for (int i = len; i <= n; i += i & -i) { bc[i] += sign; bs[i] += (long long)sign * len; }
    }
    pair<long long,long long> pre(int i) {       // (count, sum) of runs with length <= i
        long long c = 0, s = 0;
        for (; i > 0; i -= i & -i) { c += bc[i]; s += bs[i]; }
        return {c, s};
    }
    // number of "same colour" edges strictly between zero edges a and b going clockwise (a==b -> n-1)
    int gap(int a, int b) { return ((b - a - 1) % n + n) % n; }
public:
    vector<int> numberOfAlternatingGroups(vector<int>& colors, vector<vector<int>>& queries) {
        n = colors.size();
        bc.assign(n + 1, 0); bs.assign(n + 1, 0);
        set<int> zeros;                           // edge i (tile i -> i+1) is 0 when both tiles share a colour
        for (int i = 0; i < n; i++) if (colors[i] == colors[(i + 1) % n]) zeros.insert(i);
        // runs of alternating edges lie between consecutive zero edges
        for (auto it = zeros.begin(); it != zeros.end(); ++it) {
            auto nx = next(it); if (nx == zeros.end()) nx = zeros.begin();
            add(gap(*it, *nx), +1);
        }
        auto neighbours = [&](int p) {           // previous and next zero edge around p (circular)
            auto it = zeros.lower_bound(p);
            int b = (it == zeros.end()) ? *zeros.begin() : *it;
            int a = (it == zeros.begin()) ? *zeros.rbegin() : *prev(it);
            return make_pair(a, b);
        };
        auto setEdge = [&](int p, bool isZero) {
            if (isZero == (bool)zeros.count(p)) return;
            if (isZero) {                         // split one run into two
                if (!zeros.empty()) {
                    auto [a, b] = neighbours(p);
                    add(gap(a, b), -1); add(gap(a, p), +1); add(gap(p, b), +1);
                } else add(n - 1, +1);
                zeros.insert(p);
            } else {                              // merge two runs into one
                zeros.erase(p);
                if (!zeros.empty()) {
                    auto [a, b] = neighbours(p);
                    add(gap(a, p), -1); add(gap(p, b), -1); add(gap(a, b), +1);
                } else add(n - 1, -1);
            }
        };
        vector<int> ans;
        for (auto& q : queries) {
            if (q[0] == 1) {
                int s = q[1];
                if (zeros.empty()) { ans.push_back(n); continue; }   // whole circle alternates
                int t = s - 1;                    // a group of size s needs t consecutive alternating edges
                auto all = pre(n), low = pre(t - 1);
                long long c = all.first - low.first, sm = all.second - low.second;
                ans.push_back((int)(sm - c * (t - 1)));   // a run of length L holds L - t + 1 groups
            } else {
                int i = q[1];
                if (colors[i] == q[2]) continue;
                colors[i] = q[2];
                int l = (i - 1 + n) % n;
                setEdge(l, colors[l] == colors[i]);
                setEdge(i, colors[i] == colors[(i + 1) % n]);
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int> c, vector<vector<int>> qs) {
    int n = c.size(); vector<int> res;
    for (auto& q : qs) {
        if (q[0] == 2) { c[q[1]] = q[2]; continue; }
        int s = q[1], cnt = 0;
        for (int st = 0; st < n; st++) {
            bool ok = true;
            for (int k = 0; k + 1 < s; k++) if (c[(st + k) % n] == c[(st + k + 1) % n]) { ok = false; break; }
            cnt += ok;
        }
        res.push_back(cnt);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<int> c{0,1,1,0,1}; vector<vector<int>> q{{2,1,0},{1,4}}; ok &= Solution().numberOfAlternatingGroups(c, q) == vector<int>{2}; }
    { vector<int> c{0,0,1,0,1,1}; vector<vector<int>> q{{1,3},{2,3,0},{1,5}}; ok &= Solution().numberOfAlternatingGroups(c, q) == vector<int>({2,0}); }
    if (!ok) cout << "FAIL 3245 examples\n";
    mt19937 rng(3245);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 4 + rng() % 7; vector<int> c(n); for (auto& x : c) x = rng() % 2;
        vector<vector<int>> qs;
        for (int k = 0; k < 30; k++) {
            if (rng() % 2) qs.push_back({1, 3 + (int)(rng() % (n - 3))});
            else qs.push_back({2, (int)(rng() % n), (int)(rng() % 2)});
        }
        auto c2 = c;
        if (Solution().numberOfAlternatingGroups(c2, qs) != brute(c, qs)) { ok = false; cout << "FAIL 3245 brute\n"; }
    }
    cout << (ok ? "OK 3245" : "FAIL 3245") << "\n";
}
