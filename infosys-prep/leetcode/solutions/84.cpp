// LC 84 Largest Rectangle in Histogram
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size(), best = 0;
        vector<int> st;                       // indices with increasing heights
        for (int i = 0; i <= n; i++) {
            int h = (i == n) ? 0 : heights[i];   // height 0 at the end flushes the stack
            // bar st.back() cannot extend past i: its rectangle spans (new top, i)
            while (!st.empty() && heights[st.back()] >= h) {
                int height = heights[st.back()]; st.pop_back();
                int leftBound = st.empty() ? -1 : st.back();   // first shorter bar on the left
                best = max(best, height * (i - leftBound - 1));
            }
            st.push_back(i);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& h) {
    int n = h.size(), best = 0;
    for (int i = 0; i < n; i++) { int mn = INT_MAX; for (int j = i; j < n; j++) { mn = min(mn, h[j]); best = max(best, mn * (j - i + 1)); } }
    return best;
}
int main() {
    bool ok = true;
    {
        vector<int> h = {2,1,5,6,2,3}; if (Solution().largestRectangleArea(h) != 10) { ok = false; cout << "FAIL 84 ex1\n"; }
    }
    {
        vector<int> h = {2,4}; if (Solution().largestRectangleArea(h) != 4) { ok = false; cout << "FAIL 84 ex2\n"; }
    }
    mt19937 rng(25);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> h(n); for (auto& x : h) x = rng() % 8;
        if (Solution().largestRectangleArea(h) != brute(h)) { ok = false; cout << "FAIL 84 brute\n"; }
    }
    if (ok) cout << "OK 84\n";
}
