// LC 2470 Number of Subarrays With LCM Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarrayLCM(vector<int>& nums, int k) {
        int n = nums.size(), cnt = 0;
        for (int i = 0; i < n; i++) {
            long long l = 1;                          // LCM of nums[i..j]
            for (int j = i; j < n; j++) {
                l = l / __gcd(l, (long long)nums[j]) * nums[j];
                if (k % l != 0) break;                // LCM no longer divides k: it can never come back to k
                if (l == k) cnt++;
            }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        long long l = 1; bool big = false;
        for (int t = i; t <= j; t++) { l = l / __gcd(l, (long long)a[t]) * a[t]; if (l > 1000000) { big = true; break; } }
        if (!big && l == k) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{3,6,2,7,1}; ok &= Solution().subarrayLCM(a, 6) == 4; }
    { vector<int> a{3}; ok &= Solution().subarrayLCM(a, 2) == 0; }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 12;
        int k = 1 + rng() % 24;
        if (Solution().subarrayLCM(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2470" : "FAIL 2470") << "\n";
}
