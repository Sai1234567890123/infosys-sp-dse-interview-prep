// LC 2001 Number of Pairs of Interchangeable Rectangles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long interchangeableRectangles(vector<vector<int>>& rectangles) {
        map<pair<int,int>, long long> seen;   // reduced ratio (w/g, h/g) -> rectangles so far
        long long pairs = 0;
        for (auto& r : rectangles) {
            int g = gcd(r[0], r[1]);
            auto key = make_pair(r[0] / g, r[1] / g);   // exact ratio, no floating point
            pairs += seen[key];                // pair with every earlier rectangle of the same ratio
            seen[key]++;
        }
        return pairs;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& r) {
    long long c = 0;
    for (size_t i = 0; i < r.size(); i++) for (size_t j = i + 1; j < r.size(); j++)
        if ((long long)r[i][0] * r[j][1] == (long long)r[j][0] * r[i][1]) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{4,8},{3,6},{10,20},{15,30}}; ok &= Solution().interchangeableRectangles(r) == 6; }
    { vector<vector<int>> r{{4,5},{7,8}}; ok &= Solution().interchangeableRectangles(r) == 0; }
    mt19937 rng(149);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<vector<int>> r(n);
        for (auto& x : r) x = {1 + (int)(rng() % 8), 1 + (int)(rng() % 8)};
        if (Solution().interchangeableRectangles(r) != brute(r)) { ok = false; cout << "FAIL 2001 case\n"; }
    }
    cout << (ok ? "OK 2001" : "FAIL 2001") << "\n";
}
