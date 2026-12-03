// LC 632 Smallest Range Covering Elements from K Lists
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int k = nums.size();
        // min-heap of (value, list index, position in list): one pointer per list
        priority_queue<array<int,3>, vector<array<int,3>>, greater<array<int,3>>> pq;
        int curMax = INT_MIN;
        for (int i = 0; i < k; i++) {
            pq.push({nums[i][0], i, 0});
            curMax = max(curMax, nums[i][0]);
        }
        int bestL = pq.top()[0], bestR = curMax;
        while (true) {
            auto [v, i, j] = pq.top(); pq.pop();     // v is the current minimum
            if (curMax - v < bestR - bestL) { bestL = v; bestR = curMax; }
            if (j + 1 == (int)nums[i].size()) break;  // list i exhausted: no window can cover it anymore
            int nv = nums[i][j + 1];                  // advance the pointer of the list that held the min
            pq.push({nv, i, j + 1});
            curMax = max(curMax, nv);
        }
        return {bestL, bestR};
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>> nums) {
    vector<int> vals; for (auto &l : nums) for (int x : l) vals.push_back(x);
    sort(vals.begin(), vals.end());
    int bl = 0, br = 0; bool have = false;
    for (int a : vals) for (int b : vals) if (a <= b) {
        bool ok = true;
        for (auto &l : nums) { bool f = false; for (int x : l) if (x >= a && x <= b) f = true; if (!f) ok = false; }
        if (!ok) continue;
        if (!have || b - a < br - bl || (b - a == br - bl && a < bl)) { bl = a; br = b; have = true; }
    }
    return {bl, br};
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{4,10,15,24,26},{0,9,12,20},{5,18,22,30}}; ok &= Solution().smallestRange(a) == vector<int>{20,24}; }
    { vector<vector<int>> a{{1,2,3},{1,2,3},{1,2,3}}; ok &= Solution().smallestRange(a) == vector<int>{1,1}; }
    mt19937 rng(42);
    for (int it = 0; it < 400 && ok; it++) {
        int k = 1 + rng() % 4; vector<vector<int>> a(k);
        for (auto &l : a) { int m = 1 + rng() % 5; for (int t = 0; t < m; t++) l.push_back((int)(rng() % 21) - 10); sort(l.begin(), l.end()); }
        auto b = a;
        if (Solution().smallestRange(a) != brute(b)) { ok = false; cout << "mismatch at it " << it << "\n"; }
    }
    cout << (ok ? "OK 632" : "FAIL 632") << "\n";
}
