// LC 2813 Maximum Elegance of a K-Length Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long findMaximumElegance(vector<vector<int>>& items, int k) {
        sort(items.begin(), items.end(), [](const vector<int>& a, const vector<int>& b) { return a[0] > b[0]; });
        unordered_set<int> cats;
        vector<long long> dup;                    // profits of chosen items whose category was already chosen
        long long profit = 0;
        for (int i = 0; i < k; i++) {             // start with the k most profitable items
            profit += items[i][0];
            if (!cats.insert(items[i][1]).second) dup.push_back(items[i][0]);   // pushed in decreasing order
        }
        long long d = cats.size();
        long long best = profit + d * d;
        for (int i = k; i < (int)items.size() && !dup.empty(); i++) {
            if (cats.count(items[i][1])) continue;    // a known category cannot raise distinct count
            cats.insert(items[i][1]);
            profit += items[i][0] - dup.back();       // swap out the cheapest duplicate
            dup.pop_back();
            d++;
            best = max(best, profit + d * d);
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<vector<int>> items, int k) {
    int n = items.size(); long long best = LLONG_MIN;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != k) continue;
        long long p = 0; set<int> c; for (int i = 0; i < n; i++) if (m >> i & 1) { p += items[i][0]; c.insert(items[i][1]); }
        long long d = c.size(); best = max(best, p + d * d);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> it{{3,2},{5,1},{10,1}}; ok &= Solution().findMaximumElegance(it, 2) == 17; }
    { vector<vector<int>> it{{3,1},{3,1},{2,2},{5,3}}; ok &= Solution().findMaximumElegance(it, 3) == 19; }
    { vector<vector<int>> it{{1,1},{2,1},{3,1}}; ok &= Solution().findMaximumElegance(it, 3) == 7; }
    if (!ok) { cout << "FAIL 2813 examples\n"; return 0; }
    mt19937 rng(53);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 12; vector<vector<int>> it(n); for (auto &v : it) v = {(int)(1 + rng() % 20), (int)(1 + rng() % n)};
        int k = 1 + rng() % n;
        if (Solution().findMaximumElegance(it, k) != brute(it, k)) { cout << "FAIL 2813 brute\n"; return 0; }
    }
    cout << "OK 2813\n";
}
