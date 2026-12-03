// LC 768 Max Chunks To Make Sorted II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        vector<int> st;   // stack of chunk maxima, increasing from bottom to top
        for (int x : arr) {
            int mx = x;
            // x is smaller than some earlier chunk's max, so it must join (merge) those chunks
            while (!st.empty() && st.back() > x) { mx = max(mx, st.back()); st.pop_back(); }
            st.push_back(mx);   // merged chunk keeps the largest max
        }
        return st.size();
    }
};
// ---- tests ----
int brute(vector<int> a) {
    vector<int> s = a; sort(s.begin(), s.end());
    int n = a.size(), cnt = 0;
    for (int i = 0; i < n; i++) {   // cut after i if prefix multisets match
        vector<int> p(a.begin(), a.begin() + i + 1); sort(p.begin(), p.end());
        if (equal(p.begin(), p.end(), s.begin())) cnt++;
    }
    return cnt;
}
int main() {
    bool ok = true;
    { vector<int> a{5,4,3,2,1}; ok &= Solution().maxChunksToSorted(a) == 1; }
    { vector<int> a{2,1,3,4,4}; ok &= Solution().maxChunksToSorted(a) == 4; }
    if (!ok) { cout << "FAIL 768 examples\n"; return 0; }
    mt19937 rng(19);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 5;
        if (Solution().maxChunksToSorted(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 768" : "FAIL 768 brute") << "\n";
}
