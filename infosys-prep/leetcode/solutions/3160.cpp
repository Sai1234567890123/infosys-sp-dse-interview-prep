// LC 3160 Find the Number of Distinct Colors Among the Balls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> queryResults(int limit, vector<vector<int>>& queries) {
        unordered_map<int, int> ballColor;   // ball -> current color (only touched balls)
        unordered_map<int, int> colorCnt;    // color -> number of balls with it
        vector<int> res;
        for (auto& q : queries) {
            int x = q[0], y = q[1];
            auto it = ballColor.find(x);
            if (it != ballColor.end()) {                       // remove old color
                if (--colorCnt[it->second] == 0) colorCnt.erase(it->second);
            }
            ballColor[x] = y;
            colorCnt[y]++;
            res.push_back(colorCnt.size());                    // distinct colors in use
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int limit, vector<vector<int>>& q) {
    map<int,int> b; vector<int> r;
    for (auto& v : q) { b[v[0]] = v[1]; set<int> s; for (auto& p : b) s.insert(p.second); r.push_back(s.size()); }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{1,4},{2,5},{1,3},{3,4}}; ok &= Solution().queryResults(4,q) == vector<int>{1,2,2,3}; }
    { vector<vector<int>> q{{0,1},{1,2},{2,2},{3,4},{4,5}}; ok &= Solution().queryResults(4,q) == vector<int>{1,2,2,3,4}; }
    mt19937 rng(2);
    for (int t = 0; t < 300 && ok; t++) {
        int lim = 1 + rng() % 5, n = 1 + rng() % 10; vector<vector<int>> q(n);
        for (auto& v : q) v = {(int)(rng() % (lim + 1)), (int)(1 + rng() % 4)};
        ok &= Solution().queryResults(lim, q) == brute(lim, q);
    }
    puts(ok ? "OK 3160" : "FAIL 3160");
}
