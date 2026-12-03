// LC 3334 Find the Maximum Factor Score of Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxScore(vector<int>& nums) {
        int n = nums.size();
        auto lcm = [](long long a, long long b) { return a / __gcd(a, b) * b; };
        // pre[i] = gcd/lcm of nums[0..i-1], suf[i] = gcd/lcm of nums[i..n-1]; gcd(0, x) = x, lcm(1, x) = x
        vector<long long> pg(n + 1, 0), pl(n + 1, 1), sg(n + 1, 0), sl(n + 1, 1);
        for (int i = 0; i < n; i++) { pg[i + 1] = __gcd(pg[i], (long long)nums[i]); pl[i + 1] = lcm(pl[i], nums[i]); }
        for (int i = n - 1; i >= 0; i--) { sg[i] = __gcd(sg[i + 1], (long long)nums[i]); sl[i] = lcm(sl[i + 1], nums[i]); }
        long long best = pg[n] * pl[n];                  // remove nothing
        for (int i = 0; i < n && n > 1; i++) {          // remove nums[i]: combine prefix and suffix
            long long g = __gcd(pg[i], sg[i + 1]), l = lcm(pl[i], sl[i + 1]);
            best = max(best, g * l);
        }
        return best;                                     // empty array scores 0, never better
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long best = 0;
    for (int skip = -1; skip < n; skip++) {
        long long g = 0, l = 1; bool any = false;
        for (int i = 0; i < n; i++) if (i != skip) { g = __gcd(g, (long long)a[i]); l = l / __gcd(l, (long long)a[i]) * a[i]; any = true; }
        if (any) best = max(best, g * l);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,8,16}; ok &= Solution().maxScore(a) == 64; }
    { vector<int> a{1,2,3,4,5}; ok &= Solution().maxScore(a) == 60; }
    { vector<int> a{3}; ok &= Solution().maxScore(a) == 9; }
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        if (Solution().maxScore(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 3334" : "FAIL 3334") << "\n";
}
