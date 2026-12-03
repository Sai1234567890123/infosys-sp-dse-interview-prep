// LC 2763 Sum of Imbalance Numbers of All Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumImbalanceNumbers(vector<int>& nums) {
        int n = nums.size(), total = 0;
        for (int l = 0; l < n; l++) {
            vector<char> seen(n + 2, 0);   // values are in [1, n]
            int blocks = 0;                // groups of consecutive values present
            for (int r = l; r < n; r++) {
                int x = nums[r];
                if (!seen[x]) {
                    seen[x] = 1;
                    blocks += 1 - seen[x - 1] - seen[x + 1];   // new block, maybe merged with neighbours
                }
                total += blocks - 1;       // imbalance = number of gaps = blocks - 1
            }
        }
        return total;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), s = 0;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        vector<int> b(a.begin() + l, a.begin() + r + 1); sort(b.begin(), b.end());
        for (size_t i = 0; i + 1 < b.size(); i++) if (b[i+1] - b[i] > 1) s++;
    }
    return s;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tests = {{{2,3,1,4}, 3}, {{1,3,3,3,5}, 8}};
    for (auto& [a, exp] : tests) {
        int got = Solution().sumImbalanceNumbers(a);
        if (got != exp) { ok = false; cout << "FAIL 2763 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(2763);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 9 + 1; vector<int> a(n); for (auto& x : a) x = rng() % n + 1;
        int g = Solution().sumImbalanceNumbers(a), b = brute(a);
        if (g != b) { ok = false; cout << "FAIL 2763 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 2763\n";
}
