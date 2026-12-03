// LC 3229 Minimum Operations to Make Array Equal to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumOperations(vector<int>& nums, vector<int>& target) {
        long long ans = 0, prev = 0;                 // prev = needed change d[i-1] (0 before the array)
        for (int i = 0; i < (int)nums.size(); i++) {
            long long d = (long long)target[i] - nums[i];
            if (d > 0 && prev > 0) ans += max(0LL, d - prev);        // same direction: extend old ops, pay only the rise
            else if (d < 0 && prev < 0) ans += max(0LL, prev - d);
            else ans += llabs(d);                                    // sign changed: all new operations
            prev = d;
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> d) {                          // BFS on the difference array, values kept in [-4, 4]
    int n = d.size();
    auto enc = [&](const vector<int>& v) { int c = 0; for (int x : v) c = c * 9 + (x + 4); return c; };
    map<int,int> dist; queue<vector<int>> q; dist[enc(d)] = 0; q.push(d);
    while (!q.empty()) {
        auto v = q.front(); q.pop(); int cd = dist[enc(v)];
        if (all_of(v.begin(), v.end(), [](int x) { return x == 0; })) return cd;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) for (int s : {-1, 1}) {
            auto w = v; bool okv = true;
            for (int i = l; i <= r; i++) { w[i] += s; if (abs(w[i]) > 4) okv = false; }
            if (!okv) continue;
            int e = enc(w); if (dist.count(e)) continue; dist[e] = cd + 1; q.push(w);
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,1,2}, b{4,6,2,4}; ok &= Solution().minimumOperations(a, b) == 2; }
    { vector<int> a{1,3,2}, b{2,1,4}; ok &= Solution().minimumOperations(a, b) == 5; }
    if (!ok) { cout << "FAIL 3229 examples\n"; return 0; }
    mt19937 rng(37);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 4; vector<int> a(n), b(n), d(n);
        for (int i = 0; i < n; i++) { a[i] = 5 + rng() % 4; d[i] = (int)(rng() % 7) - 3; b[i] = a[i] + d[i]; }
        if (Solution().minimumOperations(a, b) != brute(d)) { cout << "FAIL 3229 brute\n"; return 0; }
    }
    cout << "OK 3229\n";
}
