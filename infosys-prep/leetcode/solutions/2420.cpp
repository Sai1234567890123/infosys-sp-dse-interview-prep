// LC 2420 Find All Good Indices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> goodIndices(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);
        // L[i] = length of the non-increasing run ending at i
        for (int i = 1; i < n; i++) if (nums[i] <= nums[i - 1]) L[i] = L[i - 1] + 1;
        // R[i] = length of the non-decreasing run starting at i
        for (int i = n - 2; i >= 0; i--) if (nums[i] <= nums[i + 1]) R[i] = R[i + 1] + 1;
        vector<int> res;
        for (int i = k; i < n - k; i++)
            if (L[i - 1] >= k && R[i + 1] >= k) res.push_back(i);   // nums[i] itself is not part of either run
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int> a, int k) { int n = a.size(); vector<int> r;
    for (int i = k; i < n - k; i++) { bool g = true; for (int j = i - k; j < i - 1; j++) if (a[j] < a[j+1]) g = false; for (int j = i + 1; j < i + k; j++) if (a[j] > a[j+1]) g = false; if (g) r.push_back(i); }
    return r; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, vector<int> exp) { if (Solution().goodIndices(a, k) != exp) { ok = false; puts("FAIL 2420"); } };
    chk({2,1,1,1,3,4,1}, 2, {2,3}); chk({2,1,1,2}, 2, {});
    mt19937 rng(15);
    for (int t = 0; t < 400; t++) { int n = rng() % 10 + 3, k = rng() % (n / 2) + 1; vector<int> a(n); for (auto& v : a) v = rng() % 4 + 1; chk(a, k, brute(a, k)); }
    if (ok) puts("OK 2420");
}
