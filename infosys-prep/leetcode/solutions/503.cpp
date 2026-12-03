// LC 503 Next Greater Element II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1), st;   // st holds indices still waiting for a greater element
        for (int k = 0; k < 2 * n; k++) {   // second lap handles the wrap-around
            int i = k % n;
            while (!st.empty() && nums[st.back()] < nums[i]) { res[st.back()] = nums[i]; st.pop_back(); }
            if (k < n) st.push_back(i);       // only push each index once
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& a) {
    int n = a.size(); vector<int> r(n, -1);
    for (int i = 0; i < n; i++) for (int d = 1; d < n; d++) if (a[(i + d) % n] > a[i]) { r[i] = a[(i + d) % n]; break; }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1}; ok &= Solution().nextGreaterElements(a) == vector<int>{2,-1,2}; }
    { vector<int> a{1,2,3,4,3}; ok &= Solution().nextGreaterElements(a) == vector<int>{2,3,4,-1,4}; }
    if (!ok) { cout << "FAIL 503 examples\n"; return 0; }
    mt19937 rng(37);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        if (Solution().nextGreaterElements(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 503" : "FAIL 503 brute") << "\n";
}
