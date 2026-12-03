// LC 2289 Steps to Make Array Non-decreasing
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int totalSteps(vector<int>& nums) {
        // steps(x) = round in which x is removed (0 = never). x is removed iff a bigger value is to its left.
        // Before x can be eaten, the smaller-or-equal elements between x and that bigger value must go first.
        vector<pair<int,int>> st;                       // (value, steps), values strictly decreasing
        int ans = 0;
        for (int x : nums) {
            int cur = 0;
            while (!st.empty() && st.back().first <= x) {   // these die before x can be reached
                cur = max(cur, st.back().second);
                st.pop_back();
            }
            int steps = st.empty() ? 0 : cur + 1;       // no bigger element on the left -> survives
            ans = max(ans, steps);
            st.push_back({x, steps});
        }
        return ans;
    }
};
// ---- tests ----
int sim(vector<int> a) {
    int steps = 0;
    while (true) {
        vector<int> b{a[0]}; for (size_t i = 1; i < a.size(); i++) if (a[i-1] <= a[i]) b.push_back(a[i]);
        if (b.size() == a.size()) return steps;
        a = b; steps++;
    }
}
int main() {
    bool ok = true;
    { vector<int> a{5,3,4,4,7,3,6,11,8,5,11}; ok &= Solution().totalSteps(a) == 3; }
    { vector<int> a{4,5,7,7,13}; ok &= Solution().totalSteps(a) == 0; }
    mt19937 rng(33);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 8;
        if (Solution().totalSteps(a) != sim(a)) ok = false;
    }
    cout << (ok ? "OK 2289" : "FAIL 2289") << "\n";
}
