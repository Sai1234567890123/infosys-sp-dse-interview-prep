// LC 399 Evaluate Division
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        // graph: edge a -> b with weight a/b, and b -> a with weight b/a
        unordered_map<string, vector<pair<string, double>>> g;
        for (size_t i = 0; i < equations.size(); i++) {
            g[equations[i][0]].push_back({equations[i][1], values[i]});
            g[equations[i][1]].push_back({equations[i][0], 1.0 / values[i]});
        }
        vector<double> res;
        for (auto& q : queries) {
            const string &src = q[0], &dst = q[1];
            if (!g.count(src) || !g.count(dst)) { res.push_back(-1.0); continue; }   // unknown variable
            // BFS from src carrying the product src/node along the path
            unordered_map<string, double> val{{src, 1.0}};
            queue<string> bq; bq.push(src);
            while (!bq.empty() && !val.count(dst)) {
                string u = bq.front(); bq.pop();
                for (auto& [v, w] : g[u])
                    if (!val.count(v)) { val[v] = val[u] * w; bq.push(v); }   // src/v = src/u * u/v
            }
            res.push_back(val.count(dst) ? val[dst] : -1.0);
        }
        return res;
    }
};
// ---- tests ----
bool same(vector<double> a, vector<double> b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) if (fabs(a[i] - b[i]) > 1e-5) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<vector<string>> e{{"a","b"},{"b","c"}}; vector<double> v{2.0,3.0};
      vector<vector<string>> q{{"a","c"},{"b","a"},{"a","e"},{"a","a"},{"x","x"}};
      ok &= same(Solution().calcEquation(e, v, q), {6.0,0.5,-1.0,1.0,-1.0}); }
    { vector<vector<string>> e{{"a","b"},{"b","c"},{"bc","cd"}}; vector<double> v{1.5,2.5,5.0};
      vector<vector<string>> q{{"a","c"},{"c","b"},{"bc","cd"},{"cd","bc"}};
      ok &= same(Solution().calcEquation(e, v, q), {3.75,0.4,5.0,0.2}); }
    { vector<vector<string>> e{{"a","b"}}; vector<double> v{0.5};
      vector<vector<string>> q{{"a","b"},{"b","a"},{"a","c"},{"x","y"}};
      ok &= same(Solution().calcEquation(e, v, q), {0.5,2.0,-1.0,-1.0}); }
    // random consistent systems: hidden positive values, equations from random pairs
    mt19937 rng(79);
    for (int it = 0; it < 300 && ok; it++) {
        int nv = 2 + rng() % 5; vector<double> hid(nv); for (auto& h : hid) h = 1 + rng() % 9;
        vector<string> name; for (int i = 0; i < nv; i++) name.push_back(string(1, 'a' + i));
        int ne = 1 + rng() % 5; vector<vector<string>> e; vector<double> v;
        vector<int> p(nv); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        set<int> appear;
        for (int k = 0; k < ne; k++) { int a = rng() % nv, b = rng() % nv; e.push_back({name[a], name[b]}); v.push_back(hid[a] / hid[b]); p[f(a)] = f(b); appear.insert(a); appear.insert(b); }
        vector<vector<string>> q; vector<double> exp;
        for (int a = 0; a < nv; a++) for (int b = 0; b < nv; b++) {
            q.push_back({name[a], name[b]});
            exp.push_back(appear.count(a) && appear.count(b) && f(a) == f(b) ? hid[a] / hid[b] : -1.0);
        }
        if (!same(Solution().calcEquation(e, v, q), exp)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 399" : "FAIL 399") << "\n";
}
