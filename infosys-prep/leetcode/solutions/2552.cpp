// LC 2552 Count Increasing Quadruplets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countQuadruplets(vector<int>& nums) {
        int n = nums.size();
        // cnt[j] = number of (i, k) seen so far with i < j < k and nums[i] < nums[k] < nums[j]
        vector<long long> cnt(n, 0);
        long long ans = 0;
        for (int l = 0; l < n; l++) {   // treat index l as the newest element
            long long smaller = 0;      // how many i < j (so far in this loop) have nums[i] < nums[l]
            for (int j = 0; j < l; j++) {
                if (nums[j] < nums[l]) {
                    ans += cnt[j];      // l works as the 4th index for every triple centered at j
                    smaller++;
                } else {
                    cnt[j] += smaller;  // l works as k for j: each earlier i with nums[i] < nums[l] is an i
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) for (int l = k + 1; l < n; l++)
        c += a[i] < a[k] && a[k] < a[j] && a[j] < a[l];
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {1,3,2,4,5}, b = {1,2,3,4};
    if (Solution().countQuadruplets(a) != 2) { ok = false; cout << "FAIL 2552 ex1\n"; }
    if (Solution().countQuadruplets(b) != 0) { ok = false; cout << "FAIL 2552 ex2\n"; }
    mt19937 rng(35);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 4; vector<int> v(n); iota(v.begin(), v.end(), 1); shuffle(v.begin(), v.end(), rng);
        if (brute(v) != Solution().countQuadruplets(v)) { ok = false; cout << "FAIL 2552 brute\n"; }
    }
    if (ok) cout << "OK 2552\n";
}
