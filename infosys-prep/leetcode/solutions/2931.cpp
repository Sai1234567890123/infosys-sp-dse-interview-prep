// LC 2931 Maximum Spending After Buying Items
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxSpending(vector<vector<int>>& values) {
        // Buying the cheapest available item each day is always possible (each shop's
        // rightmost item is its cheapest), so items are bought in globally sorted order.
        vector<int> all;
        for (auto &row : values) all.insert(all.end(), row.begin(), row.end());
        sort(all.begin(), all.end());
        long long total = 0;
        for (size_t d = 0; d < all.size(); d++) total += (long long)all[d] * (long long)(d + 1);  // day d+1
        return total;
    }
};
// ---- tests ----
map<vector<int>, long long> memo;
long long go(const vector<vector<int>>& v, vector<int>& left, int day) {   // left[i] = items still in shop i
    if (memo.count(left)) return memo[left];
    long long best = 0; bool any = false;
    for (size_t i = 0; i < v.size(); i++) if (left[i] > 0) {
        any = true; int val = v[i][left[i] - 1]; left[i]--;
        best = max(best, (long long)val * day + go(v, left, day + 1)); left[i]++;
    }
    return memo[left] = any ? best : 0;
}
int main() {
    bool ok = true;
    { vector<vector<int>> v{{8,5,2},{6,4,1},{9,7,3}}; ok &= Solution().maxSpending(v) == 285; }
    { vector<vector<int>> v{{10,8,6,4,2},{9,7,5,3,2}}; ok &= Solution().maxSpending(v) == 386; }
    if (!ok) cout << "FAIL 2931 example\n";
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 3; vector<vector<int>> v(m, vector<int>(n));
        for (auto &r : v) { for (auto &x : r) x = 1 + rng() % 20; sort(r.rbegin(), r.rend()); }
        memo.clear(); vector<int> left(m, n);
        long long b = go(v, left, 1);
        if (Solution().maxSpending(v) != b) { ok = false; cout << "FAIL 2931 brute\n"; }
    }
    if (ok) cout << "OK 2931\n";
}
