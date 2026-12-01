// LC 42 Trapping Rain Water
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int trap(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1, leftMax = 0, rightMax = 0, water = 0;
        while (l < r) {
            // the lower side decides: its max is the real limit, since the other side has something at least as tall
            if (height[l] < height[r]) {
                leftMax = max(leftMax, height[l]);
                water += leftMax - height[l];
                l++;
            } else {
                rightMax = max(rightMax, height[r]);
                water += rightMax - height[r];
                r--;
            }
        }
        return water;
    }
};
// ---- tests ----
int brute(vector<int>& h) {
    int w = 0, n = h.size();
    for (int i = 0; i < n; i++) { int a = *max_element(h.begin(), h.begin() + i + 1), b = *max_element(h.begin() + i, h.end()); w += min(a, b) - h[i]; }
    return w;
}
int main() {
    bool ok = true;
    vector<int> a = {0,1,0,2,1,0,1,3,2,1,2,1}, b = {4,2,0,3,2,5};
    if (Solution().trap(a) != 6) { ok = false; cout << "FAIL 42 ex1\n"; }
    if (Solution().trap(b) != 9) { ok = false; cout << "FAIL 42 ex2\n"; }
    mt19937 rng(31);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> h(n); for (auto& x : h) x = rng() % 6;
        if (Solution().trap(h) != brute(h)) { ok = false; cout << "FAIL 42 brute\n"; }
    }
    if (ok) cout << "OK 42\n";
}
