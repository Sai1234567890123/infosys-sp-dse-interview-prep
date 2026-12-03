// LC 2456 Most Popular Video Creator
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<string>> mostPopularCreator(vector<string>& creators, vector<string>& ids, vector<int>& views) {
        struct Info { long long total = 0; int bestViews = -1; string bestId; };
        unordered_map<string, Info> mp;
        long long top = 0;
        for (int i = 0; i < (int)creators.size(); i++) {
            Info& c = mp[creators[i]];
            c.total += views[i];                                    // popularity
            // most viewed video, ties broken by the smaller id
            if (views[i] > c.bestViews || (views[i] == c.bestViews && ids[i] < c.bestId)) {
                c.bestViews = views[i]; c.bestId = ids[i];
            }
            top = max(top, c.total);
        }
        vector<vector<string>> res;
        for (auto& [name, c] : mp) if (c.total == top) res.push_back({name, c.bestId});
        return res;
    }
};
// ---- tests ----
vector<vector<string>> brute(const vector<string>& cr, const vector<string>& ids, const vector<int>& v) {
    int n = cr.size(); map<string, long long> tot; for (int i = 0; i < n; i++) tot[cr[i]] += v[i];
    long long mx = 0; for (auto& p : tot) mx = max(mx, p.second);
    vector<vector<string>> r;
    for (auto& p : tot) if (p.second == mx) {
        int bi = -1; for (int i = 0; i < n; i++) if (cr[i] == p.first && (bi < 0 || v[i] > v[bi] || (v[i] == v[bi] && ids[i] < ids[bi]))) bi = i;
        r.push_back({p.first, ids[bi]});
    }
    return r;
}
bool same(vector<vector<string>> a, vector<vector<string>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    { vector<string> c{"alice","bob","alice","chris"}, id{"one","two","three","four"}; vector<int> v{5,10,5,4};
      ok &= same(Solution().mostPopularCreator(c, id, v), {{"alice","one"},{"bob","two"}}); }
    { vector<string> c{"alice","alice","alice"}, id{"a","b","c"}; vector<int> v{1,2,2};
      ok &= same(Solution().mostPopularCreator(c, id, v), {{"alice","b"}}); }
    { vector<string> c{"a"}, id{"x"}; vector<int> v{0}; ok &= same(Solution().mostPopularCreator(c, id, v), {{"a","x"}}); }
    mt19937 rng(29);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<string> c(n), id(n); vector<int> v(n);
        for (int i = 0; i < n; i++) { c[i] = string(1, 'a' + rng() % 3); id[i] = string(1, 'p' + rng() % 4); v[i] = rng() % 4; }
        if (!same(Solution().mostPopularCreator(c, id, v), brute(c, id, v))) ok = false;
    }
    cout << (ok ? "OK 2456" : "FAIL 2456") << "\n";
}
