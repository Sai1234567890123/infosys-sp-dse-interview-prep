// LC 1439 Find the Kth Smallest Sum of a Matrix With Sorted Rows
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthSmallest(vector<vector<int>>& mat, int k) {
        // keep only the k smallest sums of the rows processed so far:
        // any sum outside them can never be among the k smallest after adding more rows
        vector<int> sums = {0};
        for (auto& row : mat) {
            vector<int> next;
            for (int s : sums)
                for (int x : row) next.push_back(s + x);
            sort(next.begin(), next.end());
            if ((int)next.size() > k) next.resize(k);
            sums = next;
        }
        return sums[k - 1];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& mat, int k) {
    vector<int> all = {0};
    for (auto& row : mat) { vector<int> nx; for (int s : all) for (int x : row) nx.push_back(s + x); all = nx; }
    sort(all.begin(), all.end()); return all[k - 1];
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,3,11},{2,4,6}},{{1,3,11},{2,4,6}},{{1,10,10},{1,4,5},{2,3,6}}}; vector<int> ks = {5,9,7}, out = {7,17,9};
    for (int i = 0; i < 3; i++) if (Solution().kthSmallest(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1439 ex" << i + 1 << "\n"; }
    mt19937 rng(1439);
    for (int it = 0; it < 300 && ok; it++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1; vector<vector<int>> mat(m, vector<int>(n));
        for (auto& r : mat) { for (auto& x : r) x = rng() % 20 + 1; sort(r.begin(), r.end()); }
        int tot = 1; for (int i = 0; i < m; i++) tot *= n;
        int k = rng() % min(200, tot) + 1;
        if (Solution().kthSmallest(mat, k) != brute(mat, k)) { ok = false; cout << "FAIL 1439 brute\n"; }
    }
    if (ok) cout << "OK 1439\n";
}
