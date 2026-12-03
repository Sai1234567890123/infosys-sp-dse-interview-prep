// LC 1998 GCD Sort of an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool gcdSort(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> spf(mx + 1, 0);                   // smallest prime factor sieve
        for (int i = 2; i <= mx; i++)
            if (spf[i] == 0)
                for (int j = i; j <= mx; j += i) if (spf[j] == 0) spf[j] = i;
        // DSU over values 0..mx: a number is joined with each of its prime factors,
        // so two numbers sharing a prime end up in one group (swaps are transitive)
        vector<int> par(mx + 1);
        iota(par.begin(), par.end(), 0);
        auto find = [&](int x) {                      // iterative, with path halving
            while (par[x] != x) x = par[x] = par[par[x]];
            return x;
        };
        for (int v : nums)
            for (int x = v; x > 1; ) {
                int p = spf[x];
                par[find(v)] = find(p);
                while (x % p == 0) x /= p;
            }
        // inside a group any order is reachable, so each position must hold a value
        // from the same group as the value that belongs there after sorting
        vector<int> sorted = nums;
        sort(sorted.begin(), sorted.end());
        for (size_t i = 0; i < nums.size(); i++)
            if (find(nums[i]) != find(sorted[i])) return false;
        return true;
    }
};
// ---- tests ----
bool brute(vector<int> a) { // group indices by gcd > 1 edges, sort values inside each group
    int n = a.size(); vector<int> p(n); iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (gcd(a[i], a[j]) > 1) p[f(i)] = f(j);
    map<int, vector<int>> grp; for (int i = 0; i < n; i++) grp[f(i)].push_back(i);
    for (auto& [r, idx] : grp) { vector<int> v; for (int i : idx) v.push_back(a[i]); sort(v.begin(), v.end()); for (size_t k = 0; k < idx.size(); k++) a[idx[k]] = v[k]; }
    return is_sorted(a.begin(), a.end());
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{7,21,3},{5,2,6,2},{10,5,9,3,15}}; vector<bool> out = {true, false, true};
    for (int i = 0; i < 3; i++) if (Solution().gcdSort(in[i]) != out[i]) { ok = false; cout << "FAIL 1998 ex" << i + 1 << "\n"; }
    mt19937 rng(16);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 40 + 2;
        if (Solution().gcdSort(a) != brute(a)) { ok = false; cout << "FAIL 1998 brute\n"; }
    }
    if (ok) cout << "OK 1998\n";
}
