// LC 3096 Minimum Levels to Gain More Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumLevels(vector<int>& possible) {
        int n = possible.size(), total = 0;
        for (int p : possible) total += p ? 1 : -1;   // score of the whole game
        int alice = 0;
        for (int i = 0; i < n - 1; i++) {             // Alice plays levels 0..i, Bob needs >= 1 level
            alice += possible[i] ? 1 : -1;
            if (alice > total - alice) return i + 1;  // Bob gets the rest
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<int>& p) {
    int n = p.size();
    for (int k = 1; k < n; k++) { int a = 0, b = 0; for (int i = 0; i < n; i++) (i < k ? a : b) += p[i] ? 1 : -1; if (a > b) return k; }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> p{1,0,1,0}; ok &= Solution().minimumLevels(p) == 1; }
    { vector<int> p{1,1,1,1,1}; ok &= Solution().minimumLevels(p) == 3; }
    { vector<int> p{0,0}; ok &= Solution().minimumLevels(p) == -1; }
    mt19937 rng(3);
    for (int t = 0; t < 300 && ok; t++) { int n = 2 + rng() % 9; vector<int> p(n); for (auto& x : p) x = rng() % 2; ok &= Solution().minimumLevels(p) == brute(p); }
    puts(ok ? "OK 3096" : "FAIL 3096");
}
