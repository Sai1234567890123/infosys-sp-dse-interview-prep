// LC 2654 Minimum Number of Operations to Make All Array Elements Equal to 1
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size(), ones = count(nums.begin(), nums.end(), 1);
        if (ones > 0) return n - ones;             // each 1 spreads to a neighbour in one operation
        int shortest = INT_MAX;                    // shortest subarray with gcd 1
        for (int i = 0; i < n; i++) {
            int g = nums[i];
            for (int j = i + 1; j < n; j++) {
                g = __gcd(g, nums[j]);
                if (g == 1) { shortest = min(shortest, j - i + 1); break; }
            }
        }
        if (shortest == INT_MAX) return -1;        // gcd of the whole array > 1
        return (shortest - 1) + (n - 1);           // make the first 1, then spread it to the other n-1
    }
};
// ---- tests ----
int brute(vector<int> a) {                          // BFS over array states
    int n = a.size(); map<vector<int>, int> d; queue<vector<int>> q; d[a] = 0; q.push(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop();
        if (count(v.begin(), v.end(), 1) == n) return d[v];
        for (int i = 0; i + 1 < n; i++) {
            int g = __gcd(v[i], v[i + 1]);
            for (int k = 0; k < 2; k++) { auto w = v; w[i + k] = g; if (!d.count(w)) { d[w] = d[v] + 1; q.push(w); } }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{2,6,3,4}; ok &= Solution().minOperations(a) == 4; }
    { vector<int> a{2,10,6,14}; ok &= Solution().minOperations(a) == -1; }
    mt19937 rng(163);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 4; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 12;
        if (Solution().minOperations(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2654" : "FAIL 2654") << "\n";
}
