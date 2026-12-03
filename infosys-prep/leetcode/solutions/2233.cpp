// LC 2233 Maximum Product After K Increments
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumProduct(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        priority_queue<int, vector<int>, greater<int>> pq(nums.begin(), nums.end());  // min-heap
        while (k--) {                       // each +1 goes to the current smallest value
            int x = pq.top(); pq.pop();
            pq.push(x + 1);
        }
        long long ans = 1;
        while (!pq.empty()) { ans = ans * pq.top() % MOD; pq.pop(); }
        return (int)ans;
    }
};
// ---- tests ----
// brute: try every way to spread at most k increments (small n, k, values) and take the exact max product
long long bestExact;
void rec(vector<int>& a, int i, int left) {
    if (i == (int)a.size()) { long long p = 1; for (int x : a) p *= x; bestExact = max(bestExact, p); return; }
    for (int add = 0; add <= left; add++) { a[i] += add; rec(a, i + 1, left - add); a[i] -= add; }
}
int main() {
    bool ok = true;
    {
        vector<int> a = {0,4}; int got = Solution().maximumProduct(a, 5);
        if (got != 20) { ok = false; cout << "FAIL 2233 ex1 got " << got << "\n"; }
    }
    {
        vector<int> a = {6,3,3,2}; int got = Solution().maximumProduct(a, 2);
        if (got != 216) { ok = false; cout << "FAIL 2233 ex2 got " << got << "\n"; }
    }
    mt19937 rng(2233);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 4 + 1, k = rng() % 6 + 1;
        vector<int> a(n); for (auto& x : a) x = rng() % 6;
        bestExact = -1; vector<int> c = a; rec(c, 0, k);
        int got = Solution().maximumProduct(a, k);
        if (got != (int)(bestExact % 1000000007LL)) { ok = false; cout << "FAIL 2233 random got " << got << " exp " << bestExact << "\n"; }
    }
    if (ok) cout << "OK 2233\n";
}
