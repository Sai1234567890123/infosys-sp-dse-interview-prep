// LC 2025 Maximum Number of Ways to Partition an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToPartition(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        long long total = pre[n];
        // pivot p (1..n-1) splits [0..p-1 | p..n-1]; diff[p] = left - right = 2*pre[p] - total
        unordered_map<long long, int> leftCnt, rightCnt;   // pivots with p <= j / p > j
        for (int p = 1; p < n; p++) rightCnt[2 * pre[p] - total]++;
        int best = rightCnt.count(0) ? rightCnt[0] : 0;      // no change
        for (int j = 0; j < n; j++) {
            if (j >= 1) {                                    // pivot p = j moves to the left group
                long long d = 2 * pre[j] - total;
                rightCnt[d]--; leftCnt[d]++;
            }
            long long delta = (long long)k - nums[j];        // change nums[j] to k
            // pivot p <= j: nums[j] is on the right, right grows by delta -> need diff == delta
            // pivot p > j: nums[j] is on the left, left grows by delta -> need diff == -delta
            int ways = 0;
            auto a = leftCnt.find(delta);   if (a != leftCnt.end()) ways += a->second;
            auto b = rightCnt.find(-delta); if (b != rightCnt.end()) ways += b->second;
            best = max(best, ways);
        }
        return best;
    }
};
// ---- tests ----
int count(const vector<int>& a) {
    long long t = accumulate(a.begin(), a.end(), 0LL), l = 0; int c = 0;
    for (size_t p = 1; p < a.size(); p++) { l += a[p-1]; if (2 * l == t) c++; }
    return c;
}
int brute(vector<int> a, int k) {
    int best = count(a);
    for (size_t j = 0; j < a.size(); j++) { int old = a[j]; a[j] = k; best = max(best, count(a)); a[j] = old; }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,-1,2}; ok &= Solution().waysToPartition(a, 3) == 1; }
    { vector<int> a{0,0,0}; ok &= Solution().waysToPartition(a, 1) == 2; }
    { vector<int> a{22,4,-25,-20,-15,15,-16,7,19,-10,0,-13,-14}; ok &= Solution().waysToPartition(a, -33) == 4; }
    mt19937 rng(23);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        int k = (int)(rng() % 7) - 3;
        if (Solution().waysToPartition(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2025" : "FAIL 2025") << "\n";
}
