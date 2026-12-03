// LC 2541 Minimum Operations to Make Array Equal II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minOperations(vector<int>& nums1, vector<int>& nums2, int k) {
        if (k == 0) return nums1 == nums2 ? 0 : -1;   // no change possible at all
        long long up = 0, down = 0;                   // total increments / decrements needed (in units of k)
        for (size_t i = 0; i < nums1.size(); i++) {
            long long d = (long long)nums2[i] - nums1[i];
            if (d % k != 0) return -1;                // each index moves only in steps of k
            if (d > 0) up += d / k; else down += -d / k;
        }
        // every operation does exactly one +k and one -k, so both totals must match
        return up == down ? up : -1;
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int> b, int k) {   // BFS over small states
    if (a == b) return 0;
    if (k == 0) return -1;
    int lo = -2 * k, hi = 12 + 2 * k;
    map<vector<int>, int> dist; queue<vector<int>> q; dist[a] = 0; q.push(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop(); int dv = dist[v];
        int n = v.size();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
            auto w = v; w[i] += k; w[j] -= k;
            if (w[i] > hi || w[j] < lo) continue;
            if (dist.count(w)) continue;
            dist[w] = dv + 1;
            if (w == b) return dv + 1;
            q.push(w);
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{4,3,1,4}, b{1,3,7,1}; ok &= Solution().minOperations(a, b, 3) == 2; }
    { vector<int> a{3,8,5,2}, b{2,4,1,6}; ok &= Solution().minOperations(a, b, 1) == -1; }
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 2, k = rng() % 4;
        vector<int> a(n), b(n);
        for (auto &x : a) x = rng() % 9;
        for (auto &x : b) x = rng() % 9;
        if (rng() % 2) { b = a; int i = rng() % n, j = rng() % n; if (i != j && k) { b[i] += k * (rng() % 3); b[j] -= k * 0; } }
        auto a2 = a, b2 = b;
        if (Solution().minOperations(a2, b2, k) != brute(a, b, k)) { ok = false; cout << "FAIL 2541 case\n"; }
    }
    cout << (ok ? "OK 2541" : "FAIL 2541") << "\n";
}
