// LC 11 Container With Most Water
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxArea(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1, best = 0;
        while (l < r) {
            best = max(best, (r - l) * min(height[l], height[r]));
            // the shorter line limits the area; moving the taller one can never help
            if (height[l] < height[r]) l++;
            else r--;
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& h) { int b = 0; for (size_t i = 0; i < h.size(); i++) for (size_t j = i + 1; j < h.size(); j++) b = max(b, (int)(j - i) * min(h[i], h[j])); return b; }
int main() {
    bool ok = true;
    { vector<int> a{1,8,6,2,5,4,8,3,7}; ok &= Solution().maxArea(a) == 49; }
    { vector<int> a{1,1}; ok &= Solution().maxArea(a) == 1; }
    mt19937 rng(11);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        if (Solution().maxArea(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 11" : "FAIL 11") << "\n";
}
