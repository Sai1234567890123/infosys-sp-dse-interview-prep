// LC 135 Candy
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = ratings.size();
        vector<int> c(n, 1);                       // everyone gets at least one
        for (int i = 1; i < n; i++)                // left neighbour rule
            if (ratings[i] > ratings[i-1]) c[i] = c[i-1] + 1;
        for (int i = n - 2; i >= 0; i--)           // right neighbour rule, keep the left result too
            if (ratings[i] > ratings[i+1]) c[i] = max(c[i], c[i+1] + 1);
        return accumulate(c.begin(), c.end(), 0);
    }
};
// ---- tests ----
int brute(vector<int>& r) {   // raise candies only when forced, until nothing changes
    int n = r.size(); vector<int> c(n, 1); bool changed = true;
    while (changed) { changed = false; for (int i = 0; i < n; i++) {
        if (i > 0 && r[i] > r[i-1] && c[i] <= c[i-1]) { c[i] = c[i-1] + 1; changed = true; }
        if (i+1 < n && r[i] > r[i+1] && c[i] <= c[i+1]) { c[i] = c[i+1] + 1; changed = true; } } }
    return accumulate(c.begin(), c.end(), 0);
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{1,0,2},5},{{1,2,2},4}};
    for (auto& [v, e] : ex) if (Solution().candy(v) != e) { ok = false; printf("FAIL 135 example\n"); }
    mt19937 rng(25);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%12+1); for (auto& x : v) x = rng()%5;
        if (Solution().candy(v) != brute(v)) { ok = false; printf("FAIL 135 brute\n"); break; }
    }
    if (ok) printf("OK 135\n");
}
