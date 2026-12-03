// LC 962 Maximum Width Ramp
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxWidthRamp(vector<int>& nums) {
        int n = nums.size(), best = 0;
        vector<int> st;   // indices with strictly decreasing values: the only useful left ends
        for (int i = 0; i < n; i++)
            if (st.empty() || nums[i] < nums[st.back()]) st.push_back(i);
        // scan right ends from the far right; pop left ends once matched (a smaller j can't beat it)
        for (int j = n - 1; j >= 0 && !st.empty(); j--)
            while (!st.empty() && nums[st.back()] <= nums[j]) { best = max(best, j - st.back()); st.pop_back(); }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{6,0,8,2,1,5}; if (s.maxWidthRamp(a) != 4) ok = false; }
    { vector<int> a{9,8,1,0,1,9,4,0,4,1}; if (s.maxWidthRamp(a) != 7) ok = false; }
    mt19937 rng(20);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 2; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        int e = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[i] <= a[j]) e = max(e, j - i);
        if (s.maxWidthRamp(a) != e) ok = false;
    }
    puts(ok ? "OK 962" : "FAIL 962");
}
