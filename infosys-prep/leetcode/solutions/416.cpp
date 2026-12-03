// LC 416 Partition Equal Subset Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;            // odd total can't split evenly
        int half = total / 2;
        vector<bool> can(half + 1, false);      // can[s]: some subset sums to s
        can[0] = true;
        for (int x : nums)
            for (int s = half; s >= x; s--)     // go downward so each number is used once (0/1 knapsack)
                if (can[s - x]) can[s] = true;
        return can[half];
    }
};
// ---- tests ----
bool brute(const vector<int>& a) { int n = a.size(), t = accumulate(a.begin(), a.end(), 0); for (int m = 0; m < (1 << n); m++) { int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; if (2 * s == t) return true; } return false; }
int main() {
    bool ok = true;
    { vector<int> a{1,5,11,5}; ok &= Solution().canPartition(a) == true; }
    { vector<int> a{1,2,3,5}; ok &= Solution().canPartition(a) == false; }
    mt19937 rng(416);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 12;
        if (Solution().canPartition(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 416" : "FAIL 416") << "\n";
}
