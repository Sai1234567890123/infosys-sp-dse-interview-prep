// LC 3501 Maximize Active Section with Trade II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int n = s.size(), ones = count(s.begin(), s.end(), '1');
        // A trade removes one 1-block that sits between two 0-blocks and turns the merged zeros into 1s,
        // so the gain is (left 0-block length + right 0-block length) for two consecutive 0-blocks.
        vector<int> st, en;                                    // 0-blocks [st[i], en[i]]
        for (int i = 0; i < n; ) {
            if (s[i] == '1') { i++; continue; }
            int j = i; while (j + 1 < n && s[j+1] == '0') j++;
            st.push_back(i); en.push_back(j); i = j + 1;
        }
        int z = st.size();
        // sparse table over pair[k] = len(k) + len(k+1)
        int P = max(0, z - 1), LOG = 1;
        while ((1 << LOG) <= P) LOG++;
        vector<vector<int>> sp(LOG, vector<int>(max(P, 1), 0));
        for (int k = 0; k < P; k++) sp[0][k] = (en[k] - st[k] + 1) + (en[k+1] - st[k+1] + 1);
        for (int b = 1; b < LOG; b++)
            for (int k = 0; k + (1 << b) <= P; k++) sp[b][k] = max(sp[b-1][k], sp[b-1][k + (1 << (b-1))]);
        auto rangeMax = [&](int a, int b) {                      // max pair[a..b], a <= b
            int lg = 31 - __builtin_clz(b - a + 1);
            return max(sp[lg][a], sp[lg][b - (1 << lg) + 1]);
        };
        vector<int> ans;
        for (auto &q : queries) {
            int l = q[0], r = q[1];
            int i = lower_bound(en.begin(), en.end(), l) - en.begin();         // first 0-block touching [l, r]
            int j = upper_bound(st.begin(), st.end(), r) - st.begin() - 1;     // last 0-block touching [l, r]
            int gain = 0;
            if (i < z && j >= 0 && j - i >= 1) {
                int li = en[i] - max(st[i], l) + 1;              // end blocks may be cut by the query range
                int lj = min(en[j], r) - st[j] + 1;
                if (j == i + 1) gain = li + lj;
                else {
                    gain = max(li + (en[i+1] - st[i+1] + 1), (en[j-1] - st[j-1] + 1) + lj);
                    if (i + 1 <= j - 2) gain = max(gain, rangeMax(i + 1, j - 2));   // pairs fully inside
                }
            }
            ans.push_back(ones + gain);
        }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s, int l, int r) {
    int outside = 0; for (int i = 0; i < (int)s.size(); i++) if ((i < l || i > r) && s[i] == '1') outside++;
    string a = "1" + s.substr(l, r - l + 1) + "1";
    auto cntIn = [&](const string& t) { int c = 0; for (size_t i = 1; i + 1 < t.size(); i++) c += t[i] == '1'; return c; };
    int best = cntIn(a), m = a.size();
    for (int i = 0; i < m; i++) {
        if (a[i] != '1' || (i > 0 && a[i-1] == '1')) continue;
        int j = i; while (j + 1 < m && a[j+1] == '1') j++;
        if (i == 0 || j == m - 1) continue;                    // must be surrounded by zeros
        string b = a; for (int k = i; k <= j; k++) b[k] = '0';
        for (int p = 0; p < m; p++) {
            if (b[p] != '0' || b[p-1] != '1') continue;
            int q = p; while (b[q+1] == '0') q++;
            string c = b; for (int k = p; k <= q; k++) c[k] = '1';
            best = max(best, cntIn(c));
        }
    }
    return outside + best;
}
int main() {
    bool ok = true;
    auto run = [&](string s, vector<vector<int>> q, vector<int> exp) { ok &= Solution().maxActiveSectionsAfterTrade(s, q) == exp; };
    run("01", {{0,1}}, {1});
    run("0100", {{0,3},{0,2},{1,3},{2,3}}, {4,3,1,1});
    run("1000100", {{1,5},{0,6},{0,4}}, {6,7,2});
    run("01010", {{0,3},{1,4},{1,3}}, {4,4,2});
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string s(n, '0'); for (auto &c : s) c = '0' + rng() % 2;
        vector<vector<int>> q; vector<int> exp;
        for (int t = 0; t < 10; t++) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); q.push_back({l, r}); exp.push_back(brute(s, l, r)); }
        if (Solution().maxActiveSectionsAfterTrade(s, q) != exp) { ok = false; cout << "mismatch " << s << "\n"; }
    }
    cout << (ok ? "OK 3501" : "FAIL 3501") << "\n";
}
