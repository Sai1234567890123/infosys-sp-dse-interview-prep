// LC 2448 Minimum Cost to Make Array Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(vector<int>& nums, vector<int>& cost) {
        int n = nums.size();
        vector<pair<int,int>> a(n);
        for (int i = 0; i < n; i++) a[i] = {nums[i], cost[i]};
        sort(a.begin(), a.end());
        // Total cost is sum cost[i] * |nums[i] - x|: convex in x, minimised at the weighted median
        // (think of nums[i] repeated cost[i] times and take the ordinary median).
        long long totalW = 0;
        for (auto& p : a) totalW += p.second;
        long long acc = 0; int target = a[0].first;
        for (auto& p : a) {
            acc += p.second;
            if (2 * acc >= totalW) { target = p.first; break; }   // first value covering half the weight
        }
        long long ans = 0;
        for (auto& p : a) ans += (long long)p.second * abs(p.first - target);
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& nums, const vector<int>& cost) {
    long long best = LLONG_MAX;
    for (int x = *min_element(nums.begin(), nums.end()); x <= *max_element(nums.begin(), nums.end()); x++) {
        long long s = 0; for (size_t i = 0; i < nums.size(); i++) s += (long long)cost[i] * abs(nums[i] - x);
        best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> c, long long exp) {
        long long got = Solution().minCost(a, c);
        if (got != exp) { ok = false; cout << "FAIL 2448 got " << got << " exp " << exp << "\n"; }
    };
    chk({1,3,5,2}, {2,3,1,14}, 8); chk({2,2,2,2,2}, {4,2,8,1,3}, 0);
    mt19937 rng(149);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8; vector<int> a(n), c(n);
        for (auto& x : a) x = 1 + rng() % 30;
        for (auto& x : c) x = 1 + rng() % 20;
        chk(a, c, brute(a, c));
    }
    cout << (ok ? "OK 2448" : "FAIL 2448") << "\n";
}
