// LC 41 First Missing Positive
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();
        // place every value v in [1, n] at index v-1 (each swap fixes one value, so O(n) total)
        for (int i = 0; i < n; i++)
            while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i])
                swap(nums[i], nums[nums[i] - 1]);
        for (int i = 0; i < n; i++)
            if (nums[i] != i + 1) return i + 1;   // first slot holding the wrong value
        return n + 1;                             // 1..n all present
    }
};
// ---- tests ----
int brute(const vector<int>& a) { set<int> s(a.begin(), a.end()); int x = 1; while (s.count(x)) x++; return x; }
int main() {
    bool ok = true;
    { vector<int> a{1,2,0}; ok &= Solution().firstMissingPositive(a) == 3; }
    { vector<int> a{3,4,-1,1}; ok &= Solution().firstMissingPositive(a) == 2; }
    { vector<int> a{7,8,9,11,12}; ok &= Solution().firstMissingPositive(a) == 1; }
    { vector<int> a{INT_MIN, INT_MAX, 1}; ok &= Solution().firstMissingPositive(a) == 2; }
    if (!ok) cout << "FAIL 41 example\n";
    mt19937 rng(113);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 15) - 3;
        auto c = a;
        if (Solution().firstMissingPositive(c) != brute(a)) { ok = false; cout << "FAIL 41 brute\n"; }
    }
    if (ok) cout << "OK 41\n";
}
