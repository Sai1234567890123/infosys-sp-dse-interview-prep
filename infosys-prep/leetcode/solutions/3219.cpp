// LC 3219 Minimum Cost for Cutting Cake II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(int m, int n, vector<int>& horizontalCut, vector<int>& verticalCut) {
        sort(horizontalCut.rbegin(), horizontalCut.rend());   // most expensive lines first
        sort(verticalCut.rbegin(), verticalCut.rend());
        long long cost = 0;
        int hPieces = 1, vPieces = 1;   // rows / columns of pieces created so far
        size_t i = 0, j = 0;
        while (i < horizontalCut.size() || j < verticalCut.size()) {
            if (j == verticalCut.size() || (i < horizontalCut.size() && horizontalCut[i] >= verticalCut[j])) {
                cost += (long long)horizontalCut[i++] * vPieces;   // a horizontal line crosses every column strip
                hPieces++;
            } else {
                cost += (long long)verticalCut[j++] * hPieces;
                vPieces++;
            }
        }
        return cost;
    }
};
// ---- tests ----
long long brute(int m, int n, vector<int> h, vector<int> v) {   // interval DP over every sub-rectangle
    map<array<int,4>, long long> memo;
    function<long long(int,int,int,int)> f = [&](int r1, int r2, int c1, int c2) -> long long {
        if (r2 - r1 == 1 && c2 - c1 == 1) return 0;
        array<int,4> key = {r1, r2, c1, c2}; auto it = memo.find(key); if (it != memo.end()) return it->second;
        long long b = LLONG_MAX;
        for (int r = r1 + 1; r < r2; r++) b = min(b, h[r - 1] + f(r1, r, c1, c2) + f(r, r2, c1, c2));
        for (int c = c1 + 1; c < c2; c++) b = min(b, v[c - 1] + f(r1, r2, c1, c) + f(r1, r2, c, c2));
        return memo[key] = b; };
    return f(0, m, 0, n);
}
int main() {
    bool ok = true;
    auto chk = [&](int m, int n, vector<int> h, vector<int> v, long long exp) { long long r = Solution().minimumCost(m, n, h, v); if (r != exp) { ok = false; printf("FAIL 3219 got %lld exp %lld\n", r, exp); } };
    chk(3, 2, {1,3}, {5}, 13); chk(2, 2, {7}, {4}, 15);
    mt19937 rng(23);
    for (int t = 0; t < 300; t++) { int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<int> h(m - 1), v(n - 1); for (auto& x : h) x = rng() % 6 + 1; for (auto& x : v) x = rng() % 6 + 1; chk(m, n, h, v, brute(m, n, h, v)); }
    if (ok) puts("OK 3219");
}
