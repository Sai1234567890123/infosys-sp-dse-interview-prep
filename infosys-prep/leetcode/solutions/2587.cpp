// LC 2587 Rearrange Array to Maximize Prefix Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(vector<int>& nums) {
        sort(nums.rbegin(), nums.rend());   // largest first keeps every prefix as big as possible
        long long sum = 0;                  // up to 1e5 * 1e6 -> needs 64 bits
        int score = 0;
        for (int x : nums) {
            sum += x;
            if (sum <= 0) break;            // prefix sums only fall from here on
            score++;
        }
        return score;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    sort(a.begin(), a.end()); int best = 0;
    do {
        long long s = 0; int c = 0;
        for (int x : a) { s += x; if (s > 0) c++; }
        best = max(best, c);
    } while (next_permutation(a.begin(), a.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,-1,0,1,-3,3,-3}; ok &= Solution().maxScore(a) == 6; }
    { vector<int> a{-2,-3,0}; ok &= Solution().maxScore(a) == 0; }
    mt19937 rng(29);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 11) - 5;
        auto a2 = a;
        if (Solution().maxScore(a2) != brute(a)) { ok = false; cout << "FAIL 2587 case\n"; }
    }
    cout << (ok ? "OK 2587" : "FAIL 2587") << "\n";
}
