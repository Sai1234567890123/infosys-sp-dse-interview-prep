// LC 1872 Stone Game VIII
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int stoneGameVIII(vector<int>& stones) {
        int n = stones.size();
        vector<int> pre(n);                       // a move always scores some prefix sum pre[i], i >= 1
        pre[0] = stones[0];
        for (int i = 1; i < n; i++) pre[i] = pre[i - 1] + stones[i];
        // best = max over i >= current index of (pre[i] - best answer of the opponent after i)
        int best = pre[n - 1];                    // taking everything ends the game
        for (int i = n - 2; i >= 1; i--) best = max(best, pre[i] - best);
        return best;
    }
};
// ---- tests ----
int brute(vector<int> s) {
    if (s.size() == 1) return 0;
    int best = INT_MIN;
    for (size_t x = 2; x <= s.size(); x++) {
        int sum = 0; for (size_t i = 0; i < x; i++) sum += s[i];
        vector<int> t{sum}; t.insert(t.end(), s.begin() + x, s.end());
        best = max(best, sum - brute(t));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{-1,2,-3,4,-5}; ok &= Solution().stoneGameVIII(a) == 5; }
    { vector<int> a{7,-6,5,10,5,-2,-6}; ok &= Solution().stoneGameVIII(a) == 13; }
    { vector<int> a{-10,-12}; ok &= Solution().stoneGameVIII(a) == -22; }
    mt19937 rng(1872);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().stoneGameVIII(a) != brute(a)) { ok = false; cout << "FAIL 1872 brute\n"; }
    }
    cout << (ok ? "OK 1872" : "FAIL 1872") << "\n";
}
