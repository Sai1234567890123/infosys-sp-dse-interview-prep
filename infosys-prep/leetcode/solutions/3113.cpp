// LC 3113 Find the Number of Subarrays Where Boundary Elements Are Maximum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfSubarrays(vector<int>& nums) {
        vector<pair<int, long long>> st;           // decreasing stack of (value, how many times seen)
        long long ans = 0;
        for (int x : nums) {
            while (!st.empty() && st.back().first < x) st.pop_back();   // smaller values can't be a boundary past x
            if (!st.empty() && st.back().first == x) st.back().second++;
            else st.push_back({x, 1});
            ans += st.back().second;               // x pairs with every earlier equal x still visible (and itself)
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long c = 0;
    for (size_t i = 0; i < a.size(); i++) { int mx = 0; for (size_t j = i; j < a.size(); j++) { mx = max(mx, a[j]); if (a[i] == mx && a[j] == mx) c++; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,3,3,2}; if (Solution().numberOfSubarrays(a) != 6) ok = false; }
    { vector<int> a{3,3,3}; if (Solution().numberOfSubarrays(a) != 6) ok = false; }
    { vector<int> a{1}; if (Solution().numberOfSubarrays(a) != 1) ok = false; }
    mt19937 rng(97);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 4;
        if (brute(a) != Solution().numberOfSubarrays(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3113" : "FAIL 3113") << "\n";
}
