// LC 1944 Number of Visible People in a Queue
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        int n = heights.size();
        vector<int> ans(n, 0);
        vector<int> st;   // heights to the right, decreasing from bottom to top (the ones still visible)
        for (int i = n - 1; i >= 0; i--) {
            // everyone shorter than i is seen by i, and is then hidden behind i for people further left
            while (!st.empty() && st.back() < heights[i]) { ans[i]++; st.pop_back(); }
            if (!st.empty()) ans[i]++;   // the first taller person is also seen (and blocks the rest)
            st.push_back(heights[i]);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& h) {
    int n = h.size(); vector<int> r(n, 0);
    for (int i = 0; i < n; i++) { int mx = 0; for (int j = i + 1; j < n; j++) { if (min(h[i], h[j]) > mx) r[i]++; mx = max(mx, h[j]); } }
    return r;
}
int main() {
    bool ok = true;
    {
        vector<int> h = {10,6,8,5,11,9}; if (Solution().canSeePersonsCount(h) != vector<int>{3,1,2,1,1,0}) { ok = false; cout << "FAIL 1944 ex1\n"; }
    }
    {
        vector<int> h = {5,1,2,3,10}; if (Solution().canSeePersonsCount(h) != vector<int>{4,1,1,1,0}) { ok = false; cout << "FAIL 1944 ex2\n"; }
    }
    mt19937 rng(26);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> h(30); iota(h.begin(), h.end(), 1); shuffle(h.begin(), h.end(), rng); h.resize(n);
        if (Solution().canSeePersonsCount(h) != brute(h)) { ok = false; cout << "FAIL 1944 brute\n"; }
    }
    if (ok) cout << "OK 1944\n";
}
