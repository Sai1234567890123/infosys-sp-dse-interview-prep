// LC 274 H-Index
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();
        vector<int> cnt(n + 1, 0);                 // cnt[c] = papers with c citations (c capped at n)
        for (int c : citations) cnt[min(c, n)]++;
        int atLeast = 0;                           // papers with >= h citations
        for (int h = n; h >= 0; h--) {
            atLeast += cnt[h];
            if (atLeast >= h) return h;            // first (largest) h that works
        }
        return 0;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,0,6,1,5},{1,3,1}}; vector<int> out = {3,1};
    for (int i = 0; i < 2; i++) if (Solution().hIndex(in[i]) != out[i]) { ok = false; cout << "FAIL 274 ex" << i + 1 << "\n"; }
    mt19937 rng(36);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 15;
        int e = 0; for (int h = 0; h <= n; h++) { int c = 0; for (int x : a) c += x >= h; if (c >= h) e = h; }
        if (Solution().hIndex(a) != e) { ok = false; cout << "FAIL 274 brute\n"; }
    }
    if (ok) cout << "OK 274\n";
}
