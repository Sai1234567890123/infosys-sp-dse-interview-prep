// LC 2439 Minimize Maximum of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeArrayValue(vector<int>& nums) {
        // value only moves left, so prefix i (length i+1) can never average below ceil(sum/(i+1))
        long long sum = 0, ans = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            sum += nums[i];
            ans = max(ans, (sum + i) / (i + 1));     // ceil(sum / (i+1))
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a) {   // binary search with greedy right-to-left check
    int lo = 0, hi = 1000;
    while (lo < hi) {
        int mid = (lo + hi) / 2; long long carry = 0;
        for (int i = a.size() - 1; i > 0; i--) carry = max(0LL, a[i] + carry - mid);
        if (a[0] + carry <= mid) hi = mid; else lo = mid + 1;
    }
    return lo;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {3,7,1,6}, b = {10,1};
    ok &= s.minimizeArrayValue(a) == 5; ok &= s.minimizeArrayValue(b) == 10;
    mt19937 rng(6);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 8 + 2; vector<int> v(n); for (auto& x : v) x = rng() % 50;
        if (s.minimizeArrayValue(v) != brute(v)) ok = false;
    }
    cout << (ok ? "OK 2439" : "FAIL 2439") << endl;
}
