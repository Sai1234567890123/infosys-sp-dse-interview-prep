// LC 315 Count of Smaller Numbers After Self
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        const int OFF = 10001, M = 20003;       // shift values -10^4..10^4 to 1..20001
        vector<int> bit(M + 1, 0);
        auto add = [&](int i) { for (; i <= M; i += i & -i) bit[i]++; };
        auto sum = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
        int n = nums.size();
        vector<int> ans(n);
        for (int i = n - 1; i >= 0; i--) {      // scan from the right
            int v = nums[i] + OFF;
            ans[i] = sum(v - 1);                // how many seen values are strictly smaller
            add(v);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{5,2,6,1}; ok &= Solution().countSmaller(a) == vector<int>({2,1,1,0}); }
    { vector<int> a{-1}; ok &= Solution().countSmaller(a) == vector<int>({0}); }
    { vector<int> a{-1,-1}; ok &= Solution().countSmaller(a) == vector<int>({0,0}); }
    mt19937 rng(315);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (rng() % 5 == 0) a[0] = 10000, a[n - 1] = -10000;
        vector<int> e(n, 0);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) e[i] += a[j] < a[i];
        if (Solution().countSmaller(a) != e) { ok = false; cout << "FAIL 315 brute\n"; }
    }
    cout << (ok ? "OK 315" : "FAIL 315") << "\n";
}
