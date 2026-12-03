// LC 1575 Count All Possible Routes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countRoutes(vector<int>& locations, int start, int finish, int fuel) {
        const int MOD = 1e9 + 7;
        int n = locations.size();
        // dp[f][i] = routes that start at city i with f fuel and end at finish
        vector<vector<long long>> dp(fuel + 1, vector<long long>(n, 0));
        for (int f = 0; f <= fuel; f++)              // every move costs >= 1, so smaller f is ready first
            for (int i = 0; i < n; i++) {
                long long ways = (i == finish);      // we may stop here (route can pass finish and continue)
                for (int j = 0; j < n; j++) {
                    if (j == i) continue;
                    int d = abs(locations[i] - locations[j]);
                    if (d <= f) ways += dp[f - d][j];
                }
                dp[f][i] = ways % MOD;
            }
        return (int)dp[fuel][start];
    }
};
// ---- tests ----
long long brute(const vector<int>& loc, int cur, int fin, int f) {   // enumerate routes directly
    long long c = (cur == fin);
    for (int j = 0; j < (int)loc.size(); j++) if (j != cur && abs(loc[cur] - loc[j]) <= f) c += brute(loc, j, fin, f - abs(loc[cur] - loc[j]));
    return c;
}
int main() {
    bool ok = true;
    { vector<int> l{2,3,6,8,4}; ok &= Solution().countRoutes(l, 1, 3, 5) == 4; }
    { vector<int> l{4,3,1}; ok &= Solution().countRoutes(l, 1, 0, 6) == 5; }
    { vector<int> l{5,2,1}; ok &= Solution().countRoutes(l, 0, 2, 3) == 0; }
    mt19937 rng(32);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 4; set<int> st; while ((int)st.size() < n) st.insert(1 + rng() % 10);
        vector<int> l(st.begin(), st.end()); shuffle(l.begin(), l.end(), rng);
        int s = rng() % n, f = rng() % n, fuel = 1 + rng() % 9;
        if (Solution().countRoutes(l, s, f, fuel) != brute(l, s, f, fuel) % 1000000007) ok = false;
    }
    { vector<int> l(100); iota(l.begin(), l.end(), 1); Solution().countRoutes(l, 0, 99, 200); }   // max size runs fast
    cout << (ok ? "OK 1575" : "FAIL 1575") << "\n";
}
