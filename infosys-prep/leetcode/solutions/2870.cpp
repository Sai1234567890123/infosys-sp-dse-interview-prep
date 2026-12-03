// LC 2870 Minimum Number of Operations to Make Array Empty
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;
        int ops = 0;
        for (auto& [v, c] : cnt) {
            if (c == 1) return -1;        // a single copy can never be removed
            ops += (c + 2) / 3;           // ceil(c/3): use triples, fix the remainder with pairs
        }
        return ops;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,3,3,2,2,4,2,3,4}; ok &= Solution().minOperations(a) == 4; }
    { vector<int> a{2,1,2,2,3,3}; ok &= Solution().minOperations(a) == -1; }
    // brute: best[c] = min ops to remove c equal items using 2s and 3s
    vector<int> best(60, 1e9); best[0] = 0;
    for (int c = 2; c < 60; c++) best[c] = min(best[c - 2], c >= 3 ? best[c - 3] : (int)1e9) + 1;
    mt19937 rng(41);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 15; vector<int> a(n); for (auto& v : a) v = 1 + rng() % 4;
        map<int, int> c; for (int v : a) c[v]++;
        int want = 0; for (auto& [v, k] : c) { if (best[k] >= 1e9) { want = -1; break; } want += best[k]; }
        if (Solution().minOperations(a) != want) ok = false;
    }
    cout << (ok ? "OK 2870" : "FAIL 2870") << "\n";
}
