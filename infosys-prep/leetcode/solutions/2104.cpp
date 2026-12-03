// LC 2104 Sum of Subarray Ranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // sum over all subarrays of max (sign=+1) using a monotonic stack; for min, negate the values
    long long sumMax(const vector<long long>& a) {
        int n = a.size();
        vector<int> left(n), right(n);
        stack<int> st;
        for (int i = 0; i < n; i++) {             // previous index with value >= a[i]
            while (!st.empty() && a[st.top()] < a[i]) st.pop();
            left[i] = st.empty() ? -1 : st.top(); st.push(i);
        }
        st = stack<int>();
        for (int i = n - 1; i >= 0; i--) {        // next index with value > a[i] (strict: ties counted once)
            while (!st.empty() && a[st.top()] <= a[i]) st.pop();
            right[i] = st.empty() ? n : st.top(); st.push(i);
        }
        long long s = 0;
        for (int i = 0; i < n; i++) s += a[i] * (i - left[i]) * (right[i] - i);  // a[i] is max of this many subarrays
        return s;
    }
public:
    long long subArrayRanges(vector<int>& nums) {
        vector<long long> a(nums.begin(), nums.end()), b(a);
        for (auto& x : b) x = -x;
        return sumMax(a) + sumMax(b);             // sum(max) - sum(min) = sumMax(a) + sumMax(-a)
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    long long s = 0;
    for (size_t i = 0; i < a.size(); i++) { int mx = a[i], mn = a[i]; for (size_t j = i; j < a.size(); j++) { mx = max(mx, a[j]); mn = min(mn, a[j]); s += mx - mn; } }
    return s;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3},{1,3,3},{4,-2,-3,4,1}}; vector<long long> out = {4,4,59};
    for (int i = 0; i < 3; i++) if (Solution().subArrayRanges(in[i]) != out[i]) { ok = false; cout << "FAIL 2104 ex" << i + 1 << "\n"; }
    mt19937 rng(4);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        if (Solution().subArrayRanges(a) != brute(a)) { ok = false; cout << "FAIL 2104 brute\n"; }
    }
    if (ok) cout << "OK 2104\n";
}
