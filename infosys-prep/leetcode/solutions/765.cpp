// LC 765 Couples Holding Hands
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwapsCouples(vector<int>& row) {
        int m = row.size(), swaps = 0;
        vector<int> pos(m);                           // pos[person] = seat
        for (int i = 0; i < m; i++) pos[row[i]] = i;
        for (int i = 0; i < m; i += 2) {
            int partner = row[i] ^ 1;                 // couples are (0,1), (2,3), ...
            if (row[i + 1] == partner) continue;
            int j = pos[partner];                     // bring the partner next to row[i]
            swap(row[i + 1], row[j]);
            pos[row[j]] = j; pos[row[i + 1]] = i + 1;
            swaps++;                                  // each swap seats at least one couple for good
        }
        return swaps;
    }
};
// ---- tests ----
int brute(vector<int> r) { // BFS over arrangements
    map<vector<int>, int> d; queue<vector<int>> q; d[r] = 0; q.push(r);
    while (!q.empty()) { auto c = q.front(); q.pop(); bool done = true;
        for (size_t i = 0; i < c.size(); i += 2) if ((c[i] ^ 1) != c[i + 1]) done = false;
        if (done) return d[c];
        for (size_t i = 0; i < c.size(); i++) for (size_t j = i + 1; j < c.size(); j++) { auto e = c; swap(e[i], e[j]); if (!d.count(e)) { d[e] = d[c] + 1; q.push(e); } } }
    return -1;
}
int main() {
    bool ok = true;
    vector<int> a = {0,2,1,3}, b = {3,2,0,1};
    if (Solution().minSwapsCouples(a) != 1) { ok = false; cout << "FAIL 765 ex1\n"; }
    if (Solution().minSwapsCouples(b) != 0) { ok = false; cout << "FAIL 765 ex2\n"; }
    mt19937 rng(29);
    for (int t = 0; t < 200 && ok; t++) {
        int m = 2 * (rng() % 4 + 1); vector<int> r(m); iota(r.begin(), r.end(), 0); shuffle(r.begin(), r.end(), rng);
        int exp = brute(r);
        if (Solution().minSwapsCouples(r) != exp) { ok = false; cout << "FAIL 765 brute\n"; }
    }
    if (ok) cout << "OK 765\n";
}
