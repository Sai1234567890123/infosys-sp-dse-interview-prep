// LC 1744 Can You Eat Your Favorite Candy on Your Favorite Day?
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> canEat(vector<int>& candiesCount, vector<vector<int>>& queries) {
        int n = candiesCount.size();
        vector<long long> pre(n + 1, 0);      // pre[i] = candies of types 0..i-1
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + candiesCount[i];
        vector<bool> ans;
        for (auto& q : queries) {
            long long type = q[0], day = q[1], cap = q[2];
            long long minEaten = day + 1;     // eating 1 per day for days 0..day
            long long maxEaten = (day + 1) * cap; // eating cap per day
            // need some count in [minEaten, maxEaten] that lands inside type's range (pre[type], pre[type+1]]
            ans.push_back(minEaten <= pre[type + 1] && maxEaten > pre[type]);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<int> c1 = {7,4,5,3,8}, c2 = {5,2,6,4,1};
    vector<vector<int>> q1 = {{0,2,2},{4,2,4},{2,13,1000000000}}, q2 = {{3,1,2},{4,10,3},{3,10,100},{4,100,30},{1,3,1}};
    if (Solution().canEat(c1, q1) != vector<bool>{true,false,true}) { ok = false; cout << "FAIL 1744 ex1\n"; }
    if (Solution().canEat(c2, q2) != vector<bool>{false,true,true,false,false}) { ok = false; cout << "FAIL 1744 ex2\n"; }
    mt19937 rng(19);
    for (int t = 0; t < 400; t++) { // brute: reachable sets of "candies eaten after day d"
        int n = rng() % 4 + 1; vector<int> c(n); for (auto& x : c) x = rng() % 5 + 1;
        int type = rng() % n, day = rng() % 6, cap = rng() % 4 + 1;
        int tot = accumulate(c.begin(), c.end(), 0); vector<int> pre(n + 1); for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + c[i];
        set<int> before = {0}; bool can = false;
        for (int d = 0; d <= day; d++) { set<int> nx;
            for (int e : before) for (int k = 1; k <= cap && e + k <= tot; k++) {
                if (d == day && e + k > pre[type] && e < pre[type + 1]) can = true; // today's range (e, e+k] hits the type
                nx.insert(e + k); }
            before = nx; }
        vector<vector<int>> q = {{type, day, cap}};
        if (Solution().canEat(c, q)[0] != can) { ok = false; cout << "FAIL 1744 brute\n"; break; }
    }
    if (ok) cout << "OK 1744\n";
}
