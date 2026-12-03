// LC 1477 Find Two Non-overlapping Sub-arrays Each With Target Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        const int INF = INT_MAX / 2;
        vector<int> best(n, INF);   // best[i]: shortest target-sum window ending at or before i
        int ans = INF, l = 0;
        long long sum = 0;
        for (int r = 0; r < n; r++) {
            sum += arr[r];
            while (sum > target) sum -= arr[l++];            // all values positive: shrink window
            if (sum == target) {
                int len = r - l + 1;
                if (l > 0 && best[l - 1] < INF) ans = min(ans, best[l - 1] + len);  // pair with one fully to the left
                best[r] = len;
            }
            if (r > 0) best[r] = min(best[r], best[r - 1]);
        }
        return ans >= INF ? -1 : ans;
    }
};
// ---- tests ----
int brute(vector<int>& a, int t) {
    int n = a.size(), ans = INT_MAX; vector<pair<int,int>> w;
    for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j]; if (s == t) w.push_back({i, j}); } }
    for (auto &x : w) for (auto &y : w) if (x.second < y.first) ans = min(ans, x.second - x.first + 1 + y.second - y.first + 1);
    return ans == INT_MAX ? -1 : ans;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,2,4,3}; ok &= Solution().minSumOfLengths(a, 3) == 2; }
    { vector<int> a{7,3,4,7}; ok &= Solution().minSumOfLengths(a, 7) == 2; }
    { vector<int> a{4,3,2,6,2,3,4}; ok &= Solution().minSumOfLengths(a, 6) == -1; }
    if (!ok) { cout << "FAIL 1477 examples\n"; return 0; }
    mt19937 rng(23);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 5;
        int t = 1 + rng() % 10;
        if (Solution().minSumOfLengths(a, t) != brute(a, t)) { cout << "FAIL 1477 brute\n"; return 0; }
    }
    cout << "OK 1477\n";
}
