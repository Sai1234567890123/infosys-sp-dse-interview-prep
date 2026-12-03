// LC 2498 Frog Jump II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxJump(vector<int>& stones) {
        int n = stones.size();
        int ans = stones[1] - stones[0];            // n == 2: jump there and back
        // alternate stones: forward uses even indices, return uses odd ones,
        // so every jump skips exactly one stone: cost = max stones[i+2]-stones[i]
        for (int i = 0; i + 2 < n; i++) ans = max(ans, stones[i+2] - stones[i]);
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& s) {
    int n = s.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n - 2)); mask++) {   // middle stones used going forward
        vector<int> a{s[0]}, b{s[0]};
        for (int i = 1; i + 1 < n; i++) ((mask >> (i - 1)) & 1 ? a : b).push_back(s[i]);
        a.push_back(s[n-1]); b.push_back(s[n-1]);
        int c = 0;
        for (size_t i = 1; i < a.size(); i++) c = max(c, a[i] - a[i-1]);
        for (size_t i = 1; i < b.size(); i++) c = max(c, b[i] - b[i-1]);
        best = min(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{0,2,5,6,7}; ok &= Solution().maxJump(s) == 5; }
    { vector<int> s{0,3,9}; ok &= Solution().maxJump(s) == 9; }
    if (!ok) { cout << "FAIL 2498 examples\n"; return 0; }
    mt19937 rng(3);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 9;
        set<int> st{0}; while ((int)st.size() < n) st.insert(1 + rng() % 40);
        vector<int> s(st.begin(), st.end());
        if (Solution().maxJump(s) != brute(s)) { cout << "FAIL 2498 brute\n"; return 0; }
    }
    cout << "OK 2498\n";
}
