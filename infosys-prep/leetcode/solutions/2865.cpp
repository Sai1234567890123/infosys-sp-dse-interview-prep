// LC 2865 Beautiful Towers I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSumOfHeights(vector<int>& heights) {
        int n = heights.size();
        // L[i] = best sum of a non-decreasing run over 0..i that ends with height heights[i]
        // R[i] = same for a non-increasing run over i..n-1 that starts with heights[i]
        vector<long long> L(n), R(n);
        vector<int> st;                               // indices with increasing heights
        for (int i = 0; i < n; i++) {
            while (!st.empty() && heights[st.back()] >= heights[i]) st.pop_back();
            int j = st.empty() ? -1 : st.back();      // last tower shorter than heights[i]
            L[i] = (long long)heights[i] * (i - j) + (j >= 0 ? L[j] : 0);   // j+1..i all capped at heights[i]
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && heights[st.back()] >= heights[i]) st.pop_back();
            int j = st.empty() ? n : st.back();
            R[i] = (long long)heights[i] * (j - i) + (j < n ? R[j] : 0);
            st.push_back(i);
        }
        long long best = 0;
        for (int i = 0; i < n; i++) best = max(best, L[i] + R[i] - heights[i]);   // peak at i counted once
        return best;
    }
};
// ---- tests ----
long long brute(const vector<int>& h) {   // try each peak, walk outwards taking running minimum
    int n = h.size(); long long best = 0;
    for (int p = 0; p < n; p++) {
        long long s = h[p]; long long cur = h[p];
        for (int j = p - 1; j >= 0; j--) { cur = min(cur, (long long)h[j]); s += cur; }
        cur = h[p];
        for (int j = p + 1; j < n; j++) { cur = min(cur, (long long)h[j]); s += cur; }
        best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, long long want, const char* tag) {
        long long r = Solution().maximumSumOfHeights(a);
        if (r != want) { ok = false; cout << "FAIL 2865 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({5,3,4,1,1}, 13, "ex1");
    chk({6,5,3,9,2,7}, 22, "ex2");
    chk({3,2,5,5,2,3}, 18, "ex3");
    mt19937 rng(67);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12;
        vector<int> a(n); for (auto& x : a) x = 1 + rng() % 8;
        chk(a, brute(a), "brute");
    }
    cout << (ok ? "OK 2865" : "FAIL 2865") << "\n";
}
