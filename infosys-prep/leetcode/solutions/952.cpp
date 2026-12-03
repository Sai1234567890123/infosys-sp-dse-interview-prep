// LC 952 Largest Component Size by Common Factor
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) par[a] = b; }
public:
    int largestComponentSize(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1, 0);                  // smallest prime factor sieve
        for (int i = 2; i <= mx; i++) if (!spf[i])
            for (int j = i; j <= mx; j += i) if (!spf[j]) spf[j] = i;
        // DSU nodes: 0..mx are values / primes; a number is joined to each of its prime factors
        par.resize(mx + 1); iota(par.begin(), par.end(), 0);
        for (int x : nums) {
            int y = x;
            while (y > 1) {
                int p = spf[y];
                unite(x, p);                         // x shares a component with prime p
                while (y % p == 0) y /= p;
            }
        }
        unordered_map<int, int> sz;
        int best = 0;
        for (int x : nums) best = max(best, ++sz[find(x)]);   // count only real numbers
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(); vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (__gcd(a[i], a[j]) > 1) p[f(i)] = f(j);
    map<int, int> c; int b = 0; for (int i = 0; i < n; i++) b = max(b, ++c[f(i)]); return b;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{4,6,15,35},{20,50,9,63},{2,3,6,7,4,12,21,39}}; vector<int> out = {4,2,8};
    for (int i = 0; i < 3; i++) if (Solution().largestComponentSize(in[i]) != out[i]) { ok = false; cout << "FAIL 952 ex" << i + 1 << "\n"; }
    mt19937 rng(2);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 60 + 1);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        if (Solution().largestComponentSize(a) != brute(a)) { ok = false; cout << "FAIL 952 brute\n"; }
    }
    if (ok) cout << "OK 952\n";
}
