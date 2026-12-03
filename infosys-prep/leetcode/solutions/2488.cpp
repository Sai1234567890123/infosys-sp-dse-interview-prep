// LC 2488 Count Subarrays With Median K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countSubarrays(vector<int>& nums, int k) {
        int n = nums.size(), pos = find(nums.begin(), nums.end(), k) - nums.begin();
        // Score: +1 for a value > k, -1 for a value < k. Median is k iff the subarray
        // contains k and (#greater - #smaller) is 0 (odd length) or 1 (even length).
        unordered_map<int,int> leftBal;       // balance of nums[l..pos-1] for every l <= pos
        int bal = 0;
        leftBal[0]++;                         // l = pos (empty left part)
        for (int i = pos - 1; i >= 0; i--) { bal += nums[i] > k ? 1 : -1; leftBal[bal]++; }
        int ans = 0; bal = 0;
        for (int r = pos; r < n; r++) {       // balance of nums[pos+1..r]
            if (r > pos) bal += nums[r] > k ? 1 : -1;
            // need left + right == 0 or 1
            auto it0 = leftBal.find(-bal); if (it0 != leftBal.end()) ans += it0->second;
            auto it1 = leftBal.find(1 - bal); if (it1 != leftBal.end()) ans += it1->second;
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        vector<int> s(a.begin() + i, a.begin() + j + 1); sort(s.begin(), s.end());
        if (s[(s.size() - 1) / 2] == k) c++; // left middle for even length
    }
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {3,2,1,4,5}, b = {2,3,1};
    if (Solution().countSubarrays(a, 4) != 3) { ok = false; cout << "FAIL 2488 ex1\n"; }
    if (Solution().countSubarrays(b, 3) != 1) { ok = false; cout << "FAIL 2488 ex2\n"; }
    mt19937 rng(22);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 9 + 1; vector<int> v(n); iota(v.begin(), v.end(), 1); shuffle(v.begin(), v.end(), rng); int k = rng() % n + 1;
        if (Solution().countSubarrays(v, k) != brute(v, k)) { ok = false; cout << "FAIL 2488 brute\n"; break; }
    }
    if (ok) cout << "OK 2488\n";
}
