// LC 2302 Count Subarrays With Score Less Than K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countSubarrays(vector<int>& nums, long long k) {
        long long sum = 0, cnt = 0;
        int l = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            sum += nums[r];
            // positive numbers: shrinking the window only lowers the score
            while (sum * (r - l + 1) >= k) sum -= nums[l++];
            cnt += r - l + 1;                 // every subarray ending at r and starting in [l, r]
        }
        return cnt;
    }
};
// ---- tests ----
long long brute(const vector<int>& a, long long k) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) { long long s = 0; for (int j = i; j < n; j++) { s += a[j]; if (s * (j - i + 1) < k) c++; } }
    return c;
}
int main() {
    bool ok = true;
    vector<int> a = {2,1,4,3,5}, b = {1,1,1};
    if (Solution().countSubarrays(a, 10) != 6) { ok = false; cout << "FAIL 2302 ex1\n"; }
    if (Solution().countSubarrays(b, 5) != 5) { ok = false; cout << "FAIL 2302 ex2\n"; }
    mt19937 rng(6);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 10 + 1; long long k = rng() % 200 + 1;
        if (Solution().countSubarrays(v, k) != brute(v, k)) { ok = false; cout << "FAIL 2302 brute\n"; break; }
    }
    if (ok) cout << "OK 2302\n";
}
