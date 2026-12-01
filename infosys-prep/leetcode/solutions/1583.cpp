// LC 1583 Count Unhappy Friends
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int unhappyFriends(int n, vector<vector<int>>& preferences, vector<vector<int>>& pairs) {
        vector<vector<int>> rnk(n, vector<int>(n));       // rnk[x][y]: position of y in x's list
        for (int x = 0; x < n; x++) for (int k = 0; k < n - 1; k++) rnk[x][preferences[x][k]] = k;
        vector<int> mate(n);
        for (auto& p : pairs) { mate[p[0]] = p[1]; mate[p[1]] = p[0]; }
        int cnt = 0;
        for (int x = 0; x < n; x++) {
            int y = mate[x];
            for (int k = 0; k < rnk[x][y]; k++) {         // every u that x likes more than y
                int u = preferences[x][k];
                if (rnk[u][x] < rnk[u][mate[u]]) { cnt++; break; }   // u also prefers x
            }
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,2,3},{3,2,0},{3,1,0},{1,2,0}}, pr{{0,1},{2,3}}; ok &= Solution().unhappyFriends(4, p, pr) == 2; }
    { vector<vector<int>> p{{1},{0}}, pr{{1,0}}; ok &= Solution().unhappyFriends(2, p, pr) == 0; }
    { vector<vector<int>> p{{1,3,2},{2,3,0},{1,3,0},{0,2,1}}, pr{{1,3},{0,2}}; ok &= Solution().unhappyFriends(4, p, pr) == 4; }
    cout << (ok ? "OK 1583" : "FAIL 1583") << "\n";
}
