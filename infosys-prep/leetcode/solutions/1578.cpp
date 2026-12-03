// LC 1578 Minimum Time to Make Rope Colorful
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(string colors, vector<int>& neededTime) {
        int total = 0, n = colors.size();
        for (int i = 0; i < n; ) {
            int j = i, sum = 0, mx = 0;
            while (j < n && colors[j] == colors[i]) {   // one run of equal colours
                sum += neededTime[j]; mx = max(mx, neededTime[j]); j++;
            }
            total += sum - mx;                           // keep the most expensive balloon, remove the rest
            i = j;
        }
        return total;
    }
};
// ---- tests ----
int brute(string c, vector<int>& t) { // try every subset to keep
    int n = c.size(), best = INT_MAX;
    for (int s = 0; s < (1 << n); s++) { string k; int cost = 0;
        for (int i = 0; i < n; i++) { if (s >> i & 1) k += c[i]; else cost += t[i]; }
        bool good = true; for (size_t i = 1; i < k.size(); i++) if (k[i] == k[i-1]) good = false;
        if (good) best = min(best, cost); }
    return best;
}
int main() {
    bool ok = true;
    vector<string> c = {"abaac","abc","aabaa"}; vector<vector<int>> t = {{1,2,3,4,5},{1,2,3},{1,2,3,4,1}}; vector<int> out = {3,0,2};
    for (int i = 0; i < 3; i++) if (Solution().minCost(c[i], t[i]) != out[i]) { ok = false; cout << "FAIL 1578 ex" << i + 1 << "\n"; }
    mt19937 rng(13);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 10 + 1; string s; vector<int> v(n);
        for (int i = 0; i < n; i++) { s += char('a' + rng() % 2); v[i] = rng() % 9 + 1; }
        if (Solution().minCost(s, v) != brute(s, v)) { ok = false; cout << "FAIL 1578 brute\n"; }
    }
    if (ok) cout << "OK 1578\n";
}
