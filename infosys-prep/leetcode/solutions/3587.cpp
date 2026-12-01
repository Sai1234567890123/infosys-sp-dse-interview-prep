// LC 3587 Minimum Adjacent Swaps to Alternate Parity
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        vector<int> evenPos;                       // indices of even numbers, in order
        for (int i = 0; i < n; i++) if (nums[i] % 2 == 0) evenPos.push_back(i);
        int e = evenPos.size(), o = n - e;
        if (abs(e - o) > 1) return -1;
        long long best = LLONG_MAX;
        // evens go to 0,2,4,... (start = 0) or 1,3,5,... (start = 1); relative order is kept
        for (int start = 0; start < 2; start++) {
            int slots = (n - start + 1) / 2;       // number of positions of this parity
            if (slots != e) continue;
            long long cost = 0;
            for (int j = 0; j < e; j++) cost += abs(evenPos[j] - (start + 2 * j));
            best = min(best, cost);
        }
        return (int)best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().minSwaps(v); if (r != exp) { ok = false; printf("FAIL 3587 got %d exp %d\n", r, exp); } };
    chk({2,4,6,5,7}, 3); chk({2,4,5,7}, 1); chk({1,2,3}, 0); chk({4,5,6,8}, -1);
    mt19937 rng(20);
    for (int t = 0; t < 300; t++) {   // brute: BFS over permutations
        int n = rng() % 7 + 1; vector<int> v(n); iota(v.begin(), v.end(), 1); shuffle(v.begin(), v.end(), rng);
        map<vector<int>, int> d; d[v] = 0; queue<vector<int>> q; q.push(v); int ans = -1;
        while (!q.empty()) { auto u = q.front(); q.pop(); bool good = true; for (int i = 1; i < n; i++) if ((u[i] - u[i - 1]) % 2 == 0) good = false;
            if (good) { ans = d[u]; break; }
            for (int i = 0; i + 1 < n; i++) { auto w = u; swap(w[i], w[i + 1]); if (!d.count(w)) { d[w] = d[u] + 1; q.push(w); } } }
        chk(v, ans);
    }
    if (ok) puts("OK 3587");
}
