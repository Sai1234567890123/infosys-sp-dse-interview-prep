// LC 915 Partition Array into Disjoint Intervals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int partitionDisjoint(vector<int>& nums) {
        int n = nums.size();
        vector<int> sufMin(n);                       // sufMin[i] = min of nums[i..n-1]
        sufMin[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) sufMin[i] = min(sufMin[i + 1], nums[i]);
        int preMax = INT_MIN;
        for (int i = 0; i + 1 < n; i++) {
            preMax = max(preMax, nums[i]);           // max of left = nums[0..i]
            if (preMax <= sufMin[i + 1]) return i + 1;   // every left element <= every right element
        }
        return n - 1;                                // not reached for valid input
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size();
    for (int L = 1; L < n; L++) { int mx = *max_element(a.begin(), a.begin() + L), mn = *min_element(a.begin() + L, a.end()); if (mx <= mn) return L; }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{5,0,3,8,6}; ok &= Solution().partitionDisjoint(a) == 3; }
    { vector<int> a{1,1,1,0,6,12}; ok &= Solution().partitionDisjoint(a) == 4; }
    if (!ok) cout << "FAIL 915 examples\n";
    mt19937 rng(915);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % 8;
        if (brute(a) == -1) continue;
        if (Solution().partitionDisjoint(a) != brute(a)) { ok = false; cout << "FAIL 915 brute\n"; }
    }
    cout << (ok ? "OK 915" : "FAIL 915") << "\n";
}
