// LC 1 Two Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> pos;   // value -> index seen earlier
        for (int i = 0; i < (int)nums.size(); i++) {
            long long need = (long long)target - nums[i];   // avoid overflow near +-1e9
            auto it = pos.find((int)need);
            if (need >= INT_MIN && need <= INT_MAX && it != pos.end()) return {it->second, i};
            pos[nums[i]] = i;          // insert after checking, so an element isn't paired with itself
        }
        return {};
    }
};
// ---- tests ----
bool valid(const vector<int>& a, int t, vector<int> r) {
    return r.size() == 2 && r[0] != r[1] && r[0] >= 0 && r[1] >= 0 && r[0] < (int)a.size() && r[1] < (int)a.size() && (long long)a[r[0]] + a[r[1]] == t;
}
int main() {
    bool ok = true;
    { vector<int> a{2,7,11,15}; ok &= valid(a, 9, Solution().twoSum(a, 9)); }
    { vector<int> a{3,2,4}; ok &= valid(a, 6, Solution().twoSum(a, 6)); }
    { vector<int> a{3,3}; ok &= valid(a, 6, Solution().twoSum(a, 6)); }
    mt19937 rng(1);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 41) - 20;
        int i = rng() % n, j = rng() % n; if (i == j) continue; int t = a[i] + a[j];
        if (!valid(a, t, Solution().twoSum(a, t))) ok = false;
    }
    cout << (ok ? "OK 1" : "FAIL 1") << "\n";
}
