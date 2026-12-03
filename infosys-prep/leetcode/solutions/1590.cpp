// LC 1590 Make Sum Divisible by P
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        long long total = 0;
        for (int x : nums) total += x;
        int need = total % p;                 // removed subarray must have sum = need (mod p)
        if (need == 0) return 0;
        unordered_map<int,int> last;          // prefix mod -> latest index where it occurred
        last[0] = -1;
        int n = nums.size(), best = n, pre = 0;
        for (int i = 0; i < n; i++) {
            pre = (pre + nums[i]) % p;
            int want = ((pre - need) % p + p) % p; // earlier prefix that makes (pre - earlier) == need
            auto it = last.find(want);
            if (it != last.end()) best = min(best, i - it->second);
            last[pre] = i;                    // keep the latest index for the shortest window
        }
        return best == n ? -1 : best;         // removing everything is not allowed
    }
};
// ---- tests ----
int brute(const vector<int>& a, int p) {
    int n = a.size(); long long tot = 0; for (int x : a) tot += x;
    if (tot % p == 0) return 0;
    for (int len = 1; len < n; len++) for (int i = 0; i + len <= n; i++) { long long s = 0; for (int j = i; j < i + len; j++) s += a[j]; if ((tot - s) % p == 0) return len; }
    return -1;
}
int main() {
    bool ok = true;
    vector<int> a = {3,1,4,2}, b = {6,3,5,2}, c = {1,2,3};
    if (Solution().minSubarray(a, 6) != 1) { ok = false; cout << "FAIL 1590 ex1\n"; }
    if (Solution().minSubarray(b, 9) != 2) { ok = false; cout << "FAIL 1590 ex2\n"; }
    if (Solution().minSubarray(c, 3) != 0) { ok = false; cout << "FAIL 1590 ex3\n"; }
    mt19937 rng(23);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 8 + 1, p = rng() % 12 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 1000000000 + 1;
        if (Solution().minSubarray(v, p) != brute(v, p)) { ok = false; cout << "FAIL 1590 brute\n"; break; }
    }
    if (ok) cout << "OK 1590\n";
}
