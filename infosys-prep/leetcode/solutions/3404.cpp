// LC 3404 Count Special Subsequences
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfSubsequences(vector<int>& nums) {
        // need nums[p]*nums[r] == nums[q]*nums[s] with gaps q-p>1, r-q>1, s-r>1,
        // i.e. nums[p]/nums[q] == nums[s]/nums[r]; store fractions reduced by gcd
        int n = nums.size();
        vector<int> cnt(1001 * 1001, 0);                    // key = num * 1001 + den
        auto key = [](int a, int b) { int g = gcd(a, b); return (a / g) * 1001 + b / g; };
        long long ans = 0;
        for (int r = 4; r <= n - 3; r++) {
            int q = r - 2;                                  // new q becomes usable for this r
            for (int p = 0; p <= q - 2; p++) cnt[key(nums[p], nums[q])]++;
            for (int s = r + 2; s < n; s++) ans += cnt[key(nums[s], nums[r])];
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int p = 0; p < n; p++) for (int q = p + 2; q < n; q++) for (int r = q + 2; r < n; r++) for (int s = r + 2; s < n; s++)
        if (a[p] * a[r] == a[q] * a[s]) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,3,6,1}; ok &= Solution().numberOfSubsequences(a) == 1; }
    { vector<int> a{3,4,3,4,3,4,3,4}; ok &= Solution().numberOfSubsequences(a) == 3; }
    if (!ok) { cout << "FAIL 3404 examples\n"; return 0; }
    mt19937 rng(67);
    for (int it = 0; it < 400; it++) {
        int n = 7 + rng() % 12; vector<int> a(n); int lim = 1 + rng() % 12;
        for (auto &x : a) x = 1 + rng() % lim;
        if (Solution().numberOfSubsequences(a) != brute(a)) { cout << "FAIL 3404 brute\n"; return 0; }
    }
    cout << "OK 3404\n";
}
