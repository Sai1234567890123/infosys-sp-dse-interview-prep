// LC 239 Sliding Window Maximum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;          // indices; their values are strictly decreasing from front to back
        vector<int> res;
        for (int i = 0; i < (int)nums.size(); i++) {
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();          // front slid out of the window
            // a smaller value to the left of nums[i] can never be a window max again
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
            dq.push_back(i);
            if (i >= k - 1) res.push_back(nums[dq.front()]);                 // front = max of window
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a, int k) {
    vector<int> r; for (int i = 0; i + k <= (int)a.size(); i++) r.push_back(*max_element(a.begin() + i, a.begin() + i + k)); return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,-1,-3,5,3,6,7}; ok &= Solution().maxSlidingWindow(a, 3) == vector<int>({3,3,5,5,6,7}); }
    { vector<int> a{1}; ok &= Solution().maxSlidingWindow(a, 1) == vector<int>({1}); }
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 20, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5;
        if (Solution().maxSlidingWindow(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 239" : "FAIL 239") << "\n";
}
