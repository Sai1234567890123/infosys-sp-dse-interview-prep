// LC 2170 Minimum Operations to Make the Array Alternating
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // the two most frequent (count, value) pairs; missing entries are (0, 0)
    pair<pair<int, int>, pair<int, int>> top2(const unordered_map<int, int>& m) {
        pair<int, int> a{0, 0}, b{0, 0};
        for (auto& [v, c] : m) {
            if (c > a.first) { b = a; a = {c, v}; }
            else if (c > b.first) b = {c, v};
        }
        return {a, b};
    }
public:
    int minimumOperations(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, int> evenCnt, oddCnt;
        for (int i = 0; i < n; i++) (i % 2 ? oddCnt : evenCnt)[nums[i]]++;
        auto [e1, e2] = top2(evenCnt);
        auto [o1, o2] = top2(oddCnt);
        // keep the most frequent value on each side, unless both sides want the same value
        if (e1.second != o1.second) return n - e1.first - o1.first;
        return n - max(e1.first + o2.first, e2.first + o1.first);   // one side falls back to its runner-up
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{3,1,3,2,4,3}; ok &= Solution().minimumOperations(a) == 3; }
    { vector<int> a{1,2,2,2,2}; ok &= Solution().minimumOperations(a) == 2; }
    mt19937 rng(107);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 3;
        int want = INT_MAX;
        for (int x = 1; x <= 4; x++) for (int y = 1; y <= 4; y++) if (x != y) {   // 4 stands for "any other value"
            int c = 0; for (int i = 0; i < n; i++) c += a[i] != (i % 2 ? y : x); want = min(want, c);
        }
        if (Solution().minimumOperations(a) != want) ok = false;
    }
    cout << (ok ? "OK 2170" : "FAIL 2170") << "\n";
}
