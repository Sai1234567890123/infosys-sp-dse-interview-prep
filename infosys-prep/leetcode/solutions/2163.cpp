// LC 2163 Minimum Difference in Sums After Removal of Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int N = nums.size(), n = N / 3;
        // left[i] = smallest possible sum of n elements chosen from nums[0..i]
        vector<long long> left(N, 0), right(N, 0);
        priority_queue<int> mx;                        // keeps the n smallest seen so far
        long long s = 0;
        for (int i = 0; i < N; i++) {
            mx.push(nums[i]); s += nums[i];
            if ((int)mx.size() > n) { s -= mx.top(); mx.pop(); }   // drop the largest
            left[i] = s;
        }
        // right[i] = largest possible sum of n elements chosen from nums[i..N-1]
        priority_queue<int, vector<int>, greater<int>> mn;  // keeps the n largest seen so far
        s = 0;
        for (int i = N - 1; i >= 0; i--) {
            mn.push(nums[i]); s += nums[i];
            if ((int)mn.size() > n) { s -= mn.top(); mn.pop(); }   // drop the smallest
            right[i] = s;
        }
        long long ans = LLONG_MAX;
        for (int i = n - 1; i < 2 * n; i++) ans = min(ans, left[i] - right[i + 1]); // split point between i and i+1
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int N = a.size(), n = N / 3; long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << N); mask++) {
        if (__builtin_popcount(mask) != n) continue;
        vector<int> rest; for (int i = 0; i < N; i++) if (!(mask >> i & 1)) rest.push_back(a[i]);
        long long l = 0, r = 0; for (int i = 0; i < n; i++) l += rest[i], r += rest[n + i];
        best = min(best, l - r);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,1,2},{7,9,5,8,1,3}}; vector<long long> out = {-1,1};
    for (int i = 0; i < 2; i++) if (Solution().minimumDifference(in[i]) != out[i]) { ok = false; cout << "FAIL 2163 ex" << i + 1 << "\n"; }
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 3 + 1; vector<int> a(3 * n); for (auto& x : a) x = rng() % 10 + 1;
        if (Solution().minimumDifference(a) != brute(a)) { ok = false; cout << "FAIL 2163 brute\n"; }
    }
    if (ok) cout << "OK 2163\n";
}
