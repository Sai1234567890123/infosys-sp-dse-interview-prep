// LC 1673 Find the Most Competitive Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> mostCompetitive(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> st;                          // increasing stack = answer being built
        for (int i = 0; i < n; i++) {
            // pop a bigger element if enough numbers remain to still fill k slots
            while (!st.empty() && st.back() > nums[i] && (int)st.size() - 1 + (n - i) >= k) st.pop_back();
            if ((int)st.size() < k) st.push_back(nums[i]);
        }
        return st;
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& a, int k) {
    int n = a.size(); vector<int> best;
    for (int m = 0; m < (1 << n); m++) if (__builtin_popcount(m) == k) {
        vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(a[i]);
        if (best.empty() || s < best) best = s;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,2,6}; ok &= Solution().mostCompetitive(a, 2) == vector<int>({2,6}); }
    { vector<int> a{2,4,3,3,5,4,9,6}; ok &= Solution().mostCompetitive(a, 4) == vector<int>({2,3,3,4}); }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % 6;
        int k = 1 + rng() % n;
        if (Solution().mostCompetitive(a, k) != brute(a, k)) ok = false;
    }
    cout << (ok ? "OK 1673" : "FAIL 1673") << "\n";
}
