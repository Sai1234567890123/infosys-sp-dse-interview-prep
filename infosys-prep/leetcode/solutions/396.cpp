// LC 396 Rotate Function
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxRotateFunction(vector<int>& nums) {
        long long n = nums.size(), sum = 0, f = 0;
        for (int i = 0; i < n; i++) {
            sum += nums[i];
            f += (long long)i * nums[i];     // F(0)
        }
        long long best = f;
        for (int k = 1; k < n; k++) {
            // rotating once: every element gains weight 1 (+sum), except nums[n-k]
            // which drops from weight n-1 to 0 (so subtract n * nums[n-k] in total)
            f += sum - n * nums[n - k];
            best = max(best, f);
        }
        return (int)best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{4,3,2,6}; ok &= Solution().maxRotateFunction(a) == 26; }
    { vector<int> a{100}; ok &= Solution().maxRotateFunction(a) == 0; }
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 201) - 100;
        long long want = LLONG_MIN;
        for (int k = 0; k < n; k++) { long long f = 0; for (int i = 0; i < n; i++) f += (long long)i * a[(i - k + n) % n]; want = max(want, f); }
        if (Solution().maxRotateFunction(a) != want) ok = false;
    }
    cout << (ok ? "OK 396" : "FAIL 396") << "\n";
}
