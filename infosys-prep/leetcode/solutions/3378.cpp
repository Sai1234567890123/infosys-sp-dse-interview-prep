// LC 3378 Count Connected Components in LCM Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) par[a] = b; }
public:
    int countComponents(vector<int>& nums, int threshold) {
        // DSU over the values 1..threshold. Join each x with all its multiples m <= threshold.
        // If lcm(a, b) = L <= threshold, then a and b both meet at node L, so they get connected;
        // and any join through a node m only links divisors of m, whose lcm is <= m <= threshold.
        par.resize(threshold + 1); iota(par.begin(), par.end(), 0);
        int isolated = 0;
        for (int x : nums) {
            if (x > threshold) { isolated++; continue; }        // lcm(x, .) >= x > threshold: alone
            for (int m = 2 * x; m <= threshold; m += x) unite(x, m);
        }
        unordered_set<int> roots;
        for (int x : nums) if (x <= threshold) roots.insert(find(x));
        return isolated + roots.size();
    }
};
// ---- tests ----
int brute(vector<int>& a, int th) {
    int n = a.size(); vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { long long l = (long long)a[i] / __gcd(a[i], a[j]) * a[j]; if (l <= th) p[f(i)] = f(j); }
    set<int> r; for (int i = 0; i < n; i++) r.insert(f(i)); return r.size();
}
int main() {
    bool ok = true;
    { vector<int> a = {2,4,8,3,9}; if (Solution().countComponents(a, 5) != 4) { ok = false; cout << "FAIL 3378 ex1\n"; } }
    { vector<int> a = {2,4,8,3,9,12}; if (Solution().countComponents(a, 10) != 2) { ok = false; cout << "FAIL 3378 ex2\n"; } }
    mt19937 rng(24);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 50 + 1);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng); int th = rng() % 60 + 1;
        if (Solution().countComponents(a, th) != brute(a, th)) { ok = false; cout << "FAIL 3378 brute\n"; }
    }
    if (ok) cout << "OK 3378\n";
}
