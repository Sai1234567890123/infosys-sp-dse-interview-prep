// LC 2866 Beautiful Towers II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSumOfHeights(vector<int>& maxHeights) {
        int n = maxHeights.size();
        // left[i] = best sum of heights[0..i] that is non-decreasing and ends with heights[i] = maxHeights[i]
        // With a monotonic stack: the previous smaller index p "caps" everything after it,
        // so left[i] = left[p] + (i - p) * maxHeights[i].
        vector<long long> left(n), right(n);
        vector<int> st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && maxHeights[st.back()] >= maxHeights[i]) st.pop_back();
            int p = st.empty() ? -1 : st.back();
            left[i] = (p < 0 ? 0 : left[p]) + (long long)(i - p) * maxHeights[i];
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; i--) {     // mirror image for the right side
            while (!st.empty() && maxHeights[st.back()] >= maxHeights[i]) st.pop_back();
            int p = st.empty() ? n : st.back();
            right[i] = (p == n ? 0 : right[p]) + (long long)(p - i) * maxHeights[i];
            st.push_back(i);
        }
        long long best = 0;
        for (int i = 0; i < n; i++) best = max(best, left[i] + right[i] - maxHeights[i]);  // peak at i
        return best;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long best = 0;
    for (int pk = 0; pk < n; pk++) {
        long long s = a[pk]; long long cur = a[pk];
        for (int i = pk - 1; i >= 0; i--) { cur = min(cur, (long long)a[i]); s += cur; }
        cur = a[pk];
        for (int i = pk + 1; i < n; i++) { cur = min(cur, (long long)a[i]); s += cur; }
        best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{5,3,4,1,1},{6,5,3,9,2,7},{3,2,5,5,2,3}}; vector<long long> out = {13, 22, 18};
    for (int i = 0; i < 3; i++) if (Solution().maximumSumOfHeights(in[i]) != out[i]) { ok = false; cout << "FAIL 2866 ex" << i + 1 << "\n"; }
    mt19937 rng(24);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 10 + 1;
        if (Solution().maximumSumOfHeights(a) != brute(a)) { ok = false; cout << "FAIL 2866 brute\n"; }
    }
    if (ok) cout << "OK 2866\n";
}
