// LC 3186 Maximum Total Damage With Spell Casting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumTotalDamage(vector<int>& power) {
        map<int, long long> total;                 // damage value -> sum of all spells with it
        for (int p : power) total[p] += p;         // taking a value means taking all its copies
        vector<pair<int, long long>> v(total.begin(), total.end());
        int m = v.size();
        vector<long long> dp(m + 1, 0);            // dp[i] = best using the first i distinct values
        int j = 0;                                 // first index whose value is >= v[i].first - 2
        for (int i = 0; i < m; i++) {
            while (v[j].first < v[i].first - 2) j++;
            // values before j are compatible with v[i]; skip v[i] or take it with dp[j]
            dp[i + 1] = max(dp[i], dp[j] + v[i].second);
        }
        return dp[m];
    }
};
// ---- tests ----
long long brute(vector<int>& p) {
    set<int> s(p.begin(), p.end()); vector<int> d(s.begin(), s.end()); int m = d.size(); long long best = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        bool good = true; long long sum = 0;
        for (int i = 0; i < m && good; i++) if (mask >> i & 1) for (int k = i + 1; k < m; k++) if ((mask >> k & 1) && d[k] - d[i] <= 2) good = false;
        if (!good) continue;
        for (int x : p) if (mask >> (lower_bound(d.begin(), d.end(), x) - d.begin()) & 1) sum += x;
        best = max(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,3,4}; ok &= Solution().maximumTotalDamage(a) == 6; }
    { vector<int> a{7,1,6,6}; ok &= Solution().maximumTotalDamage(a) == 13; }
    mt19937 rng(151);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 14;
        if (Solution().maximumTotalDamage(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3186" : "FAIL 3186") << "\n";
}
