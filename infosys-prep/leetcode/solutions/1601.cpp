// LC 1601 Maximum Number of Achievable Transfer Requests
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumRequests(int n, vector<vector<int>>& requests) {
        int m = requests.size(), best = 0;
        for (int mask = 1; mask < (1 << m); mask++) {           // try every subset of requests
            int cnt = __builtin_popcount(mask);
            if (cnt <= best) continue;                          // cannot improve
            vector<int> net(n, 0);
            for (int i = 0; i < m; i++)
                if (mask >> i & 1) { net[requests[i][0]]--; net[requests[i][1]]++; }
            bool balanced = true;
            for (int x : net) if (x) { balanced = false; break; }   // every building nets zero
            if (balanced) best = cnt;
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1},{1,0},{0,1},{1,2},{2,0},{3,4}}, b = {{0,0},{1,2},{2,1}}, c = {{0,3},{3,1},{1,2},{2,0}};
    ok &= sol.maximumRequests(5, a) == 5;
    ok &= sol.maximumRequests(3, b) == 3;
    ok &= sol.maximumRequests(4, c) == 4;
    puts(ok ? "OK 1601" : "FAIL 1601");
}
