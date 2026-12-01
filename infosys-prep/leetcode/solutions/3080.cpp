// LC 3080 Mark Elements on Array by Performing Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> unmarkedSumArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        // smallest value first, ties by smaller index
        sort(order.begin(), order.end(), [&](int a, int b) { return nums[a] != nums[b] ? nums[a] < nums[b] : a < b; });
        vector<bool> marked(n, false);
        long long sum = accumulate(nums.begin(), nums.end(), 0LL);
        int p = 0;                            // order[p..] may still contain unmarked indices
        vector<long long> ans;
        for (auto& q : queries) {
            int idx = q[0], k = q[1];
            if (!marked[idx]) { marked[idx] = true; sum -= nums[idx]; }
            while (k > 0 && p < n) {
                int i = order[p++];
                if (marked[i]) continue;      // already marked by an index query: skip it
                marked[i] = true; sum -= nums[i]; k--;
            }
            ans.push_back(sum);
        }
        return ans;
    }
};
// ---- tests ----
vector<long long> brute(vector<int> a, const vector<vector<int>>& qs) {
    int n = a.size(); vector<bool> m(n); vector<long long> r;
    for (auto& q : qs) { m[q[0]] = true;
        for (int k = 0; k < q[1]; k++) { int b = -1; for (int i = 0; i < n; i++) if (!m[i] && (b < 0 || a[i] < a[b])) b = i; if (b < 0) break; m[b] = true; }
        long long s = 0; for (int i = 0; i < n; i++) if (!m[i]) s += a[i]; r.push_back(s); }
    return r;
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,2,1,2,3,1}, b = {1,4,2,3};
    vector<vector<int>> qa = {{1,2},{3,3},{4,2}}, qb = {{0,1}};
    if (Solution().unmarkedSumArray(a, qa) != vector<long long>{8,3,0}) { ok = false; cout << "FAIL 3080 ex1\n"; }
    if (Solution().unmarkedSumArray(b, qb) != vector<long long>{7}) { ok = false; cout << "FAIL 3080 ex2\n"; }
    mt19937 rng(16);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1, m = rng() % n + 1; vector<int> v(n); for (auto& x : v) x = rng() % 5 + 1;
        vector<vector<int>> q(m); for (auto& x : q) x = {int(rng() % n), int(rng() % n)};
        if (Solution().unmarkedSumArray(v, q) != brute(v, q)) { ok = false; cout << "FAIL 3080 brute\n"; break; }
    }
    if (ok) cout << "OK 3080\n";
}
