// LC 525 Contiguous Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        int n = nums.size();
        // treat 0 as -1: equal 0s and 1s <=> subarray sum 0 <=> equal prefix sums
        vector<int> first(2 * n + 1, -2);   // first index where each prefix value appeared (offset by n)
        first[n] = -1;                       // prefix 0 before the array starts
        int sum = 0, best = 0;
        for (int i = 0; i < n; i++) {
            sum += nums[i] ? 1 : -1;
            if (first[sum + n] == -2) first[sum + n] = i;      // keep the earliest index only
            else best = max(best, i - first[sum + n]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a) { int n = a.size(), b = 0; for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j] ? 1 : -1; if (!s) b = max(b, j - i + 1); } } return b; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().findMaxLength(a); if (r != exp) { ok = false; printf("FAIL 525 got %d exp %d\n", r, exp); } };
    chk({0,1}, 2); chk({0,1,0}, 2); chk({0,1,1,1,1,1,0,0,0}, 6);
    mt19937 rng(22);
    for (int t = 0; t < 400; t++) { int n = rng() % 14 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 2; chk(a, brute(a)); }
    if (ok) puts("OK 525");
}
