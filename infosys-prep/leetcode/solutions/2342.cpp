// LC 2342 Max Sum of a Pair With Equal Sum of Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumSum(vector<int>& nums) {
        int best[82];                         // digit sum <= 9*9 = 81 -> largest number seen with that sum
        fill(best, best + 82, -1);
        int ans = -1;
        for (int x : nums) {
            int s = 0;
            for (int t = x; t > 0; t /= 10) s += t % 10;
            if (best[s] != -1) ans = max(ans, best[s] + x);   // pair with the largest earlier partner
            best[s] = max(best[s], x);
        }
        return ans;
    }
};
// ---- tests ----
int ds(int x) { int s = 0; for (; x; x /= 10) s += x % 10; return s; }
int main() {
    bool ok = true;
    { vector<int> a{18,43,36,13,7}; ok &= Solution().maximumSum(a) == 54; }
    { vector<int> a{10,12,19,14}; ok &= Solution().maximumSum(a) == -1; }
    { vector<int> a{999999999, 999999999}; ok &= Solution().maximumSum(a) == 1999999998; }
    mt19937 rng(26);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 200;
        int b = -1; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (ds(a[i]) == ds(a[j])) b = max(b, a[i] + a[j]);
        if (Solution().maximumSum(a) != b) ok = false;
    }
    cout << (ok ? "OK 2342" : "FAIL 2342") << "\n";
}
