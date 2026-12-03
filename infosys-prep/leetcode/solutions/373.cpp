// LC 373 Find K Pairs with Smallest Sums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        // min-heap of (sum, i, j); start with (i, 0) for the first k rows
        using T = tuple<long long, int, int>;
        priority_queue<T, vector<T>, greater<T>> pq;
        for (int i = 0; i < (int)nums1.size() && i < k; i++) pq.push({(long long)nums1[i] + nums2[0], i, 0});
        vector<vector<int>> res;
        while ((int)res.size() < k && !pq.empty()) {
            auto [s, i, j] = pq.top(); pq.pop();
            res.push_back({nums1[i], nums2[j]});
            if (j + 1 < (int)nums2.size())                 // next candidate in the same row
                pq.push({(long long)nums1[i] + nums2[j + 1], i, j + 1});
        }
        return res;
    }
};
// ---- tests ----
bool valid(vector<int> a, vector<int> b, int k, vector<vector<int>> r) {
    if ((int)r.size() != k) return false;
    vector<long long> all; multiset<pair<int,int>> pool;
    for (int x : a) for (int y : b) { all.push_back((long long)x + y); pool.insert({x, y}); }
    sort(all.begin(), all.end());
    vector<long long> got;
    for (auto& p : r) {
        auto it = pool.find({p[0], p[1]}); if (it == pool.end()) return false; pool.erase(it);
        got.push_back((long long)p[0] + p[1]);
    }
    sort(got.begin(), got.end());
    return equal(got.begin(), got.end(), all.begin());
}
int main() {
    bool ok = true;
    { vector<int> a{1,7,11}, b{2,4,6}; auto r = Solution().kSmallestPairs(a, b, 3);
      ok &= r == vector<vector<int>>({{1,2},{1,4},{1,6}}); }
    { vector<int> a{1,1,2}, b{1,2,3}; auto r = Solution().kSmallestPairs(a, b, 2);
      ok &= r == vector<vector<int>>({{1,1},{1,1}}); }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6; vector<int> a(n), b(m);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        for (auto& x : b) x = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end()); sort(b.begin(), b.end());
        int k = 1 + rng() % (n * m);
        if (!valid(a, b, k, Solution().kSmallestPairs(a, b, k))) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 373" : "FAIL 373") << "\n";
}
