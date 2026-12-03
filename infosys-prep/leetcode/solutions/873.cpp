// LC 873 Length of Longest Fibonacci Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lenLongestFibSubseq(vector<int>& arr) {
        int n = arr.size(), best = 0;
        unordered_map<int, int> pos;               // value -> index (values are strictly increasing)
        for (int i = 0; i < n; i++) pos[arr[i]] = i;
        // dp[j][k] = length of the longest Fibonacci-like subsequence ending with arr[j], arr[k] (j < k)
        vector<vector<int>> dp(n, vector<int>(n, 2));
        for (int k = 0; k < n; k++)
            for (int j = k - 1; j >= 0; j--) {
                int need = arr[k] - arr[j];        // the element before arr[j]
                if (need >= arr[j]) break;         // must be smaller than arr[j]; smaller j only makes it bigger
                auto it = pos.find(need);
                if (it != pos.end()) {
                    dp[j][k] = dp[it->second][j] + 1;
                    best = max(best, dp[j][k]);
                }
            }
        return best;                               // stays 0 if no triple exists
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(a[i]);
        if (s.size() < 3) continue;
        bool ok = true;
        for (size_t i = 2; i < s.size(); i++) if (s[i] != s[i - 1] + s[i - 2]) ok = false;
        if (ok) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5,6,7,8}; ok &= Solution().lenLongestFibSubseq(a) == 5; }
    { vector<int> a{1,3,7,11,12,14,18}; ok &= Solution().lenLongestFibSubseq(a) == 3; }
    mt19937 rng(107);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 + rng() % 10; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 30);
        vector<int> a(s.begin(), s.end());
        if (Solution().lenLongestFibSubseq(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 873" : "FAIL 873") << "\n";
}
