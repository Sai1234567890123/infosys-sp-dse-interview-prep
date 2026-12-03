// LC 2857 Count Pairs of Points With Distance k
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPairs(vector<vector<int>>& coordinates, int k) {
        // (x1^x2) + (y1^y2) = k with both parts >= 0, so x1^x2 = a and y1^y2 = k-a for some a in [0, k].
        // For a point (x, y) the partner must be exactly (x^a, y^(k-a)): only k+1 candidates.
        unordered_map<long long, int> seen;          // points already processed
        seen.reserve(coordinates.size() * 2);
        auto key = [](long long x, long long y) { return x << 21 | y; };   // coordinates < 2^21
        long long ans = 0;
        for (auto& p : coordinates) {
            int x = p[0], y = p[1];
            for (int a = 0; a <= k; a++) {
                auto it = seen.find(key(x ^ a, y ^ (k - a)));
                if (it != seen.end()) ans += it->second;
            }
            seen[key(x, y)]++;
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& c, int k) {
    int r = 0;
    for (size_t i = 0; i < c.size(); i++) for (size_t j = i + 1; j < c.size(); j++) if ((c[i][0] ^ c[j][0]) + (c[i][1] ^ c[j][1]) == k) r++;
    return r;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> c = {{1,2},{4,2},{1,3},{5,2}}; if (Solution().countPairs(c, 5) != 2) { ok = false; cout << "FAIL 2857 ex1\n"; }
    }
    {
        vector<vector<int>> c = {{1,3},{1,3},{1,3},{1,3},{1,3}}; if (Solution().countPairs(c, 0) != 10) { ok = false; cout << "FAIL 2857 ex2\n"; }
    }
    mt19937 rng(34);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 20 + 2, k = rng() % 12; vector<vector<int>> c(n);
        for (auto& p : c) p = {(int)(rng() % 10), (int)(rng() % 10)};
        if (Solution().countPairs(c, k) != brute(c, k)) { ok = false; cout << "FAIL 2857 brute\n"; }
    }
    if (ok) cout << "OK 2857\n";
}
