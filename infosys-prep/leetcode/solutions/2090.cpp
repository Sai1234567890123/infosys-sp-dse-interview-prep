// LC 2090 K Radius Subarray Averages
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getAverages(vector<int>& nums, int k) {
        int n = nums.size();
        long long w = 2LL * k + 1;               // window length
        vector<int> res(n, -1);
        if (w > n) return res;                   // no full window fits
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += nums[i];                      // add right end
            if (i >= w) sum -= nums[i - w];      // drop element that left the window
            if (i >= w - 1) res[i - k] = sum / w; // window [i-w+1, i] is centred at i-k
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, vector<int> e) { Solution s; if (s.getAverages(a, k) != e) ok = false; };
    chk({7,4,3,9,1,8,5,2,6}, 3, {-1,-1,-1,5,4,4,-1,-1,-1});
    chk({100000}, 0, {100000});
    chk({8}, 100000, {-1});
    mt19937 rng(1);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % 7; vector<int> a(n); for (auto &x : a) x = rng() % 100001;
        vector<int> e(n, -1);
        for (int i = 0; i < n; i++) if (i - k >= 0 && i + k < n) { long long s = 0; for (int j = i - k; j <= i + k; j++) s += a[j]; e[i] = s / (2 * k + 1); }
        Solution s; if (s.getAverages(a, k) != e) ok = false;
    }
    puts(ok ? "OK 2090" : "FAIL 2090");
}
