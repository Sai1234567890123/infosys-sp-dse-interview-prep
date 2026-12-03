// LC 1561 Maximum Number of Coins You Can Get
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCoins(vector<int>& piles) {
        sort(piles.begin(), piles.end());
        int n = piles.size() / 3, sum = 0;
        // Bob takes the n smallest; each round Alice takes the largest left and you the next one.
        for (int i = (int)piles.size() - 2, t = 0; t < n; t++, i -= 2) sum += piles[i];
        return sum;
    }
};
// ---- tests ----
int brute(vector<int> a) {               // try every split into triplets; you get each triplet's middle
    if (a.empty()) return 0;
    int best = 0, x = a[0];
    for (size_t i = 1; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) {
        vector<int> t{x, a[i], a[j]}; sort(t.begin(), t.end());
        vector<int> rest; for (size_t q = 1; q < a.size(); q++) if (q != i && q != j) rest.push_back(a[q]);
        best = max(best, t[1] + brute(rest));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,1,2,7,8}; ok &= Solution().maxCoins(a) == 9; }
    { vector<int> a{2,4,5}; ok &= Solution().maxCoins(a) == 4; }
    { vector<int> a{9,8,7,6,5,1,2,3,4}; ok &= Solution().maxCoins(a) == 18; }
    if (!ok) cout << "FAIL 1561 example\n";
    mt19937 rng(9);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 * (1 + rng() % 3); vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 15;
        auto c = a;
        if (Solution().maxCoins(c) != brute(a)) { ok = false; cout << "FAIL 1561 brute\n"; }
    }
    if (ok) cout << "OK 1561\n";
}
