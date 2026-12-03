// LC 2588 Count the Number of Beautiful Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long beautifulSubarrays(vector<int>& nums) {
        // An operation removes bit k from two numbers, so it can clear everything
        // iff every bit appears an even number of times  <=>  XOR of the subarray is 0.
        // XOR(l..r) = pre[r] ^ pre[l-1] = 0  <=>  pre[r] == pre[l-1]: count equal prefix pairs.
        unordered_map<int, int> seen;
        seen[0] = 1;                       // empty prefix
        int pre = 0;
        long long ans = 0;
        for (int x : nums) {
            pre ^= x;
            ans += seen[pre];              // each earlier equal prefix closes a beautiful subarray
            seen[pre]++;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {   // count each bit in every subarray, all counts must be even
    int n = a.size(); long long c = 0;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        bool good = true;
        for (int b = 0; b < 21 && good; b++) { int cnt = 0; for (int i = l; i <= r; i++) cnt += a[i] >> b & 1; if (cnt % 2) good = false; }
        c += good;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, long long want, const char* tag) {
        long long r = Solution().beautifulSubarrays(a);
        if (r != want) { ok = false; cout << "FAIL 2588 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({4,3,1,2,4}, 2, "ex1");
    chk({1,10,4}, 0, "ex2");
    chk(vector<int>(100000, 0), 100000LL * 100001 / 2, "all zero");
    mt19937 rng(113);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12;
        vector<int> a(n); for (auto& x : a) x = rng() % 8;
        chk(a, brute(a), "brute");
    }
    cout << (ok ? "OK 2588" : "FAIL 2588") << "\n";
}
