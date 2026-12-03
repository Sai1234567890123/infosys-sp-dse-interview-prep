// LC 2977 Minimum Cost to Convert String II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(string source, string target, vector<string>& original, vector<string>& changed, vector<int>& cost) {
        const long long INF = LLONG_MAX / 4;
        // trie over all rule strings; a node that ends a rule string gets an id
        vector<array<int,26>> tr(1); tr[0].fill(-1);
        vector<int> idOf(1, -1);
        int ids = 0;
        auto insert = [&](const string& w) {
            int u = 0;
            for (char ch : w) {
                int c = ch - 'a';
                if (tr[u][c] == -1) { tr[u][c] = tr.size(); tr.push_back({}); tr.back().fill(-1); idOf.push_back(-1); }
                u = tr[u][c];
            }
            if (idOf[u] == -1) idOf[u] = ids++;
            return idOf[u];
        };
        int m = cost.size();
        vector<int> a(m), b(m);
        for (int i = 0; i < m; i++) { a[i] = insert(original[i]); b[i] = insert(changed[i]); }
        // Floyd-Warshall: cheapest chain of rules from string id x to id y (same length only)
        vector<vector<long long>> d(ids, vector<long long>(ids, INF));
        for (int i = 0; i < ids; i++) d[i][i] = 0;
        for (int i = 0; i < m; i++) d[a[i]][b[i]] = min(d[a[i]][b[i]], (long long)cost[i]);
        for (int k = 0; k < ids; k++) for (int i = 0; i < ids; i++) if (d[i][k] < INF)
            for (int j = 0; j < ids; j++) if (d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        int n = source.size();
        vector<long long> dp(n + 1, INF);       // dp[i]: cost to fix the first i characters
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            if (dp[i] >= INF) continue;
            if (source[i] == target[i]) dp[i + 1] = min(dp[i + 1], dp[i]);
            int u = 0, v = 0;                   // walk the trie with source and target together
            for (int j = i; j < n; j++) {
                u = tr[u][source[j] - 'a']; v = tr[v][target[j] - 'a'];
                if (u == -1 || v == -1) break;
                if (idOf[u] != -1 && idOf[v] != -1 && d[idOf[u]][idOf[v]] < INF)
                    dp[j + 1] = min(dp[j + 1], dp[i] + d[idOf[u]][idOf[v]]);   // replace block i..j
            }
        }
        return dp[n] >= INF ? -1 : dp[n];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<string> o{"a","b","c","c","e","d"}, c{"b","c","b","e","b","e"}; vector<int> w{2,5,5,1,2,20};
      ok &= Solution().minimumCost("abcd", "acbe", o, c, w) == 28; }
    { vector<string> o{"bcd","fgh","thh"}, c{"cde","thh","ghh"}; vector<int> w{1,3,5};
      ok &= Solution().minimumCost("abcdefgh", "acdeeghh", o, c, w) == 9; }
    { vector<string> o{"bcd","defgh"}, c{"ddd","ddddd"}; vector<int> w{100,1578};
      ok &= Solution().minimumCost("abcdefgh", "addddddd", o, c, w) == -1; }
    cout << (ok ? "OK 2977" : "FAIL 2977") << "\n";
}
