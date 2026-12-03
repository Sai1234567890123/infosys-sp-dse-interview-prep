// LC 611 Valid Triangle Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int triangleNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), count = 0;
        for (int k = n - 1; k >= 2; k--) {           // nums[k] = longest side
            int i = 0, j = k - 1;
            while (i < j) {
                if (nums[i] + nums[j] > nums[k]) {   // then every i' in [i, j) also works with j
                    count += j - i;
                    j--;
                } else {
                    i++;                             // nums[i] too small for this j (and any smaller j)
                }
            }
        }
        return count;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++)
        if (a[i] + a[j] > a[k] && a[i] + a[k] > a[j] && a[j] + a[k] > a[i]) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,2,3,4}; ok &= Solution().triangleNumber(a) == 3; }
    { vector<int> a{4,2,3,4}; ok &= Solution().triangleNumber(a) == 4; }
    mt19937 rng(611);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n);
        for (auto &x : a) x = rng() % 10;   // includes zeros
        vector<int> c = a;
        if (Solution().triangleNumber(c) != brute(a)) { ok = false; cout << "FAIL 611 brute\n"; }
    }
    cout << (ok ? "OK 611" : "FAIL 611") << "\n";
}
