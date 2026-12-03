// LC 1887 Reduction Operations to Make the Array Elements Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reductionOperations(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int ops = 0, level = 0;                      // level = number of distinct values below nums[i]
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] != nums[i - 1]) level++;     // one more step down to reach the minimum
            ops += level;                            // this element is reduced once per lower distinct value
        }
        return ops;
    }
};
// ---- tests ----
int brute(vector<int> a) {   // simulate the operation literally
    int ops = 0;
    while (true) {
        int mx = *max_element(a.begin(), a.end()), mn = *min_element(a.begin(), a.end());
        if (mx == mn) return ops;
        int i = min_element(a.begin(), a.end(), [&](int x, int y) { return x > y; }) - a.begin();   // first index of largest
        int nxt = INT_MIN; for (int x : a) if (x < mx) nxt = max(nxt, x);
        a[i] = nxt; ops++;
    }
}
int main() {
    bool ok = true;
    { vector<int> a{5,1,3}; ok &= Solution().reductionOperations(a) == 3; }
    { vector<int> a{1,1,1}; ok &= Solution().reductionOperations(a) == 0; }
    { vector<int> a{1,1,2,2,3}; ok &= Solution().reductionOperations(a) == 4; }
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 8;
        int b = brute(a);
        if (Solution().reductionOperations(a) != b) ok = false;
    }
    cout << (ok ? "OK 1887" : "FAIL 1887") << "\n";
}
