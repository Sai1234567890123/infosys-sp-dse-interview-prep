// LC 1524 Number of Sub-arrays With Odd Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1e9 + 7;
        long long even = 1, odd = 0, ans = 0;   // counts of prefix sums by parity (empty prefix is even)
        int parity = 0;
        for (int x : arr) {
            parity ^= x & 1;                     // parity of the current prefix sum
            // subarray (j, i] is odd when the two prefixes have different parity
            if (parity) { ans += even; odd++; }
            else        { ans += odd;  even++; }
        }
        return ans % MOD;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,3,5}; ok &= Solution().numOfSubarrays(a) == 4; }
    { vector<int> a{2,4,6}; ok &= Solution().numOfSubarrays(a) == 0; }
    { vector<int> a{1,2,3,4,5,6,7}; ok &= Solution().numOfSubarrays(a) == 16; }
    mt19937 rng(14);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 100;
        long long c = 0; for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j]; c += s & 1; } }
        if (Solution().numOfSubarrays(a) != c) ok = false;
    }
    cout << (ok ? "OK 1524" : "FAIL 1524") << "\n";
}
