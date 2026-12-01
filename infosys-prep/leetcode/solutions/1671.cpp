// LC 1671 Minimum Number of Removals to Make Mountain Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumMountainRemovals(vector<int>& nums) {
        int n = nums.size();
        vector<int> inc(n, 1), dec(n, 1);
        // inc[i] = longest strictly increasing subsequence ending at i
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                if (nums[j] < nums[i]) inc[i] = max(inc[i], inc[j] + 1);
        // dec[i] = longest strictly decreasing subsequence starting at i
        for (int i = n - 1; i >= 0; i--)
            for (int j = n - 1; j > i; j--)
                if (nums[j] < nums[i]) dec[i] = max(dec[i], dec[j] + 1);
        int best = 0;
        for (int i = 0; i < n; i++)
            if (inc[i] > 1 && dec[i] > 1)              // peak needs something on both sides
                best = max(best, inc[i] + dec[i] - 1);
        return n - best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> b; for (int i = 0; i < n; i++) if (m >> i & 1) b.push_back(a[i]);
        int k = b.size(); if (k < 3) continue;
        int p = 0; while (p + 1 < k && b[p] < b[p+1]) p++;
        if (p == 0 || p == k - 1) continue;
        int q = p; while (q + 1 < k && b[q] > b[q+1]) q++;
        if (q == k - 1) best = max(best, k);
    }
    return n - best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().minimumMountainRemovals(a) != e) ok = false, cout << "FAIL 1671 ex\n"; };
    chk({1,3,1}, 0); chk({2,1,1,5,6,2,3,1}, 3);
    mt19937 rng(16);
    int done = 0;
    while (done < 300) {
        int n = rng()%8+3; vector<int> a(n); for (auto& x : a) x = rng()%6+1;
        if (brute(a) == n) continue;   // input guarantees a mountain exists
        done++;
        if (Solution().minimumMountainRemovals(a) != brute(a)) { ok = false; cout << "FAIL 1671 brute\n"; break; }
    }
    if (ok) cout << "OK 1671\n";
}
