// LC 3026 Maximum Good Subarray Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_map<long long, long long> minPre;   // value -> smallest prefix sum just before that value
        long long pre = 0, best = LLONG_MIN;
        for (int x : nums) {
            // pre = sum of elements before x; keep the smallest such prefix for start value x
            auto it = minPre.find(x);
            if (it == minPre.end() || pre < it->second) minPre[x] = pre;
            pre += x;                                  // now pre includes x (subarray may end here)
            for (long long want : {(long long)x - k, (long long)x + k}) {
                auto jt = minPre.find(want);
                if (jt != minPre.end()) best = max(best, pre - jt->second);
            }
        }
        return best == LLONG_MIN ? 0 : best;
    }
};
// ---- tests ----
long long brute(vector<int>& v, int k) {
    long long best = LLONG_MIN; int n = v.size();
    for (int i = 0; i < n; i++) { long long s = 0; for (int j = i; j < n; j++) { s += v[j]; if (j > i && llabs((long long)v[i] - v[j]) == k) best = max(best, s); } }
    return best == LLONG_MIN ? 0 : best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3,4,5,6}, b = {-1,3,2,4,5}, c = {-1,-2,-3,-4};
    ok &= sol.maximumSubarraySum(a, 1) == 11;
    ok &= sol.maximumSubarraySum(b, 3) == 11;
    ok &= sol.maximumSubarraySum(c, 2) == -6;
    mt19937 rng(13);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 2, k = rng() % 4 + 1; vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 11) - 5;
        if (sol.maximumSubarraySum(v, k) != brute(v, k)) ok = false;
    }
    puts(ok ? "OK 3026" : "FAIL 3026");
}
