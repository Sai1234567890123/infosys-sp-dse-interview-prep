// LC 3015 Count the Number of Houses at a Certain Distance I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countOfPairs(int n, int x, int y) {
        vector<int> res(n, 0);
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) {
                // either walk along the line, or use the extra street x-y in one of two directions
                int d = min({j - i, abs(i - x) + 1 + abs(j - y), abs(i - y) + 1 + abs(j - x)});
                res[d - 1] += 2;                 // ordered pairs: (i,j) and (j,i)
            }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int n, int x, int y) {
    vector<vector<int>> d(n + 1, vector<int>(n + 1, 1e9));
    for (int i = 1; i <= n; i++) d[i][i] = 0;
    for (int i = 1; i < n; i++) d[i][i+1] = d[i+1][i] = 1;
    if (x != y) d[x][y] = d[y][x] = 1;
    for (int k = 1; k <= n; k++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    vector<int> r(n, 0); for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (i != j) r[d[i][j] - 1]++;
    return r;
}
int main() {
    bool ok = true;
    ok &= Solution().countOfPairs(3,1,3) == vector<int>{6,0,0};
    ok &= Solution().countOfPairs(5,2,4) == vector<int>{10,8,2,0,0};
    ok &= Solution().countOfPairs(4,1,1) == vector<int>{6,4,2,0};
    mt19937 rng(23);
    for (int t = 0; t < 300 && ok; t++) { int n = 2 + rng() % 12, x = 1 + rng() % n, y = 1 + rng() % n; ok &= Solution().countOfPairs(n,x,y) == brute(n,x,y); }
    puts(ok ? "OK 3015" : "FAIL 3015");
}
