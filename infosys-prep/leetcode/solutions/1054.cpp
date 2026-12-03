// LC 1054 Distant Barcodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        int n = barcodes.size();
        unordered_map<int, int> cnt;
        for (int b : barcodes) cnt[b]++;
        vector<pair<int,int>> byFreq;                 // (count, value)
        for (auto& [v, c] : cnt) byFreq.push_back({c, v});
        sort(byFreq.rbegin(), byFreq.rend());         // most frequent first
        vector<int> res(n);
        int pos = 0;                                  // fill 0,2,4,... then 1,3,5,...
        for (auto& [c, v] : byFreq)
            for (int t = 0; t < c; t++) {
                res[pos] = v;
                pos += 2;
                if (pos >= n) pos = 1;
            }
        return res;
    }
};
// ---- tests ----
bool valid(vector<int> in, vector<int> out) {
    if (in.size() != out.size()) return false;
    for (size_t i = 1; i < out.size(); i++) if (out[i] == out[i-1]) return false;
    sort(in.begin(), in.end()); sort(out.begin(), out.end()); return in == out;
}
int main() {
    bool ok = true;
    vector<vector<int>> ex = {{1,1,1,2,2,2}, {1,1,1,1,2,2,3,3}};
    for (auto& a : ex) { Solution s; auto b = a; if (!valid(a, s.rearrangeBarcodes(b))) { ok = false; cout << "FAIL 1054 example\n"; } }
    mt19937 rng(1054);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (int& x : a) x = rng() % 4 + 1;
        map<int,int> c; int mx = 0; for (int x : a) mx = max(mx, ++c[x]);
        if (mx > (n + 1) / 2) continue;              // only inputs that have an answer
        Solution s; auto b = a; if (!valid(a, s.rearrangeBarcodes(b))) { ok = false; cout << "FAIL 1054 brute\n"; }
    }
    if (ok) cout << "OK 1054\n";
}
