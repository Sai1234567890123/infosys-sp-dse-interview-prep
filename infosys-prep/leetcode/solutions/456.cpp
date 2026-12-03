// LC 456 132 Pattern
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool find132pattern(vector<int>& nums) {
        // scan from the right; st holds candidates for the "3", decreasing from bottom to top
        // third = best (largest) "2" seen so far that has a bigger "3" to its left
        stack<int> st;
        long long third = LLONG_MIN;
        for (int i = (int)nums.size() - 1; i >= 0; i--) {
            if (nums[i] < third) return true;          // nums[i] can be the "1"
            while (!st.empty() && st.top() < nums[i]) {
                third = st.top();                      // nums[i] is a "3" for this smaller value
                st.pop();
            }
            st.push(nums[i]);
        }
        return false;
    }
};
// ---- tests ----
bool brute(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (a[i] < a[k] && a[k] < a[j]) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4}; ok &= Solution().find132pattern(a) == false; }
    { vector<int> a{3,1,4,2}; ok &= Solution().find132pattern(a) == true; }
    { vector<int> a{-1,3,2,0}; ok &= Solution().find132pattern(a) == true; }
    if (!ok) { cout << "FAIL 456 examples\n"; return 0; }
    mt19937 rng(149);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 9) - 4;
        if (Solution().find132pattern(a) != brute(a)) { cout << "FAIL 456 brute\n"; return 0; }
    }
    cout << "OK 456\n";
}
