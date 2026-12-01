// LC 16 3Sum Closest
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int best = nums[0] + nums[1] + nums[2];
        for (int i = 0; i + 2 < n; i++) {
            int l = i + 1, r = n - 1;           // two pointers on the sorted suffix
            while (l < r) {
                int s = nums[i] + nums[l] + nums[r];
                if (abs(s - target) < abs(best - target)) best = s;
                if (s == target) return s;      // cannot do better
                if (s < target) l++;            // need a bigger sum
                else r--;                       // need a smaller sum
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, int t) {
    int n = a.size(), best = a[0] + a[1] + a[2];
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) {
        int s = a[i] + a[j] + a[k];
        if (abs(s - t) < abs(best - t)) best = s;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{-1,2,1,-4}; ok &= Solution().threeSumClosest(a, 1) == 2; }
    { vector<int> a{0,0,0}; ok &= Solution().threeSumClosest(a, 1) == 0; }
    mt19937 rng(16);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 8; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 41) - 20;
        int t = (int)(rng() % 81) - 40;
        vector<int> b = a;
        int got = Solution().threeSumClosest(b, t), exp = brute(a, t);
        if (abs(got - t) != abs(exp - t)) { ok = false; cout << "FAIL 16 brute t=" << t << "\n"; }
    }
    cout << (ok ? "OK 16" : "FAIL 16") << "\n";
}
