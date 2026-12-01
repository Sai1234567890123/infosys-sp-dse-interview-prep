// LC 930 Binary Subarrays With Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of subarrays whose sum is at most g (sliding window works because values are 0/1)
    int atMost(vector<int>& a, int g) {
        if (g < 0) return 0;
        int l = 0, sum = 0, cnt = 0;
        for (int r = 0; r < (int)a.size(); r++) {
            sum += a[r];
            while (sum > g) sum -= a[l++];
            cnt += r - l + 1;              // all subarrays ending at r starting in [l, r]
        }
        return cnt;
    }
public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        return atMost(nums, goal) - atMost(nums, goal - 1);   // exactly goal
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,0,1,0,1}; if (s.numSubarraysWithSum(a, 2) != 4) ok = false; }
    { vector<int> a{0,0,0,0,0}; if (s.numSubarraysWithSum(a, 0) != 15) ok = false; }
    mt19937 rng(9);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 2; int g = rng() % (n + 1);
        int c = 0; for (int i = 0; i < n; i++) { int sm = 0; for (int j = i; j < n; j++) { sm += a[j]; if (sm == g) c++; } }
        if (s.numSubarraysWithSum(a, g) != c) ok = false;
    }
    puts(ok ? "OK 930" : "FAIL 930");
}
