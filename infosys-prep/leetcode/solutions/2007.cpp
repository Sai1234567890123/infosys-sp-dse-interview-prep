// LC 2007 Find Original Array From Doubled Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findOriginalArray(vector<int>& changed) {
        if (changed.size() % 2) return {};
        int mx = *max_element(changed.begin(), changed.end());
        vector<int> cnt(mx + 1, 0);                  // values are 0..10^5
        for (int x : changed) cnt[x]++;
        vector<int> res;
        for (int x = 0; x <= mx; x++) {              // smallest unused value must be an original
            while (cnt[x] > 0) {
                cnt[x]--;
                if (2 * x > mx || cnt[2 * x] == 0) return {}; // its double is missing
                cnt[2 * x]--;
                res.push_back(x);
            }
        }
        return res;
    }
};
// ---- tests ----
bool validAns(vector<int> ch, vector<int> orig) { // orig + 2*orig must equal changed as a multiset
    if (orig.size() * 2 != ch.size()) return false;
    vector<int> d = orig; for (int x : orig) d.push_back(2 * x);
    sort(d.begin(), d.end()); sort(ch.begin(), ch.end()); return d == ch;
}
bool exists(vector<int> ch) { int n = ch.size(); if (n % 2) return false;
    for (int mask = 0; mask < (1 << n); mask++) { if (__builtin_popcount(mask) != n / 2) continue;
        vector<int> o; for (int i = 0; i < n; i++) if (mask >> i & 1) o.push_back(ch[i]); if (validAns(ch, o)) return true; }
    return false; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,3,4,2,6,8},{6,3,0,1},{1}};
    { vector<int> r = Solution().findOriginalArray(in[0]); if (!validAns(in[0], r)) { ok = false; cout << "FAIL 2007 ex1\n"; } }
    if (!Solution().findOriginalArray(in[1]).empty()) { ok = false; cout << "FAIL 2007 ex2\n"; }
    if (!Solution().findOriginalArray(in[2]).empty()) { ok = false; cout << "FAIL 2007 ex3\n"; }
    mt19937 rng(28);
    for (int it = 0; it < 500 && ok; it++) {
        vector<int> ch;
        if (rng() % 2) { int h = rng() % 5 + 1; for (int i = 0; i < h; i++) { int x = rng() % 6; ch.push_back(x); ch.push_back(2 * x); } if (rng() % 3 == 0) ch[rng() % ch.size()] = rng() % 12; }
        else { int n = rng() % 10 + 1; for (int i = 0; i < n; i++) ch.push_back(rng() % 8); }
        shuffle(ch.begin(), ch.end(), rng);
        vector<int> r = Solution().findOriginalArray(ch); bool e = exists(ch);
        if (e ? !validAns(ch, r) : !r.empty()) { ok = false; cout << "FAIL 2007 brute\n"; }
    }
    if (ok) cout << "OK 2007\n";
}
