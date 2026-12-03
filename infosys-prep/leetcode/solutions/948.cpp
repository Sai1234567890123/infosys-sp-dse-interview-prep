// LC 948 Bag of Tokens
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int bagOfTokensScore(vector<int>& tokens, int power) {
        sort(tokens.begin(), tokens.end());
        int l = 0, r = (int)tokens.size() - 1, score = 0, best = 0;
        while (l <= r) {
            if (power >= tokens[l]) {                   // face-up the cheapest token: +1 score
                power -= tokens[l++]; score++;
                best = max(best, score);
            } else if (score > 0 && l < r) {            // face-down the most valuable token: +power
                power += tokens[r--]; score--;
            } else break;
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> &t, int pw) {   // each token: unused, up, or down; try every order via permutations
    int n = t.size(), best = 0; vector<int> idx(n); iota(idx.begin(), idx.end(), 0);
    int tot = 1; for (int i = 0; i < n; i++) tot *= 3;
    for (int m = 0; m < tot; m++) {
        vector<int> c(n); int x = m; for (int i = 0; i < n; i++) { c[i] = x % 3; x /= 3; }
        sort(idx.begin(), idx.end());
        do {
            int p = pw, s = 0; bool okk = true;
            for (int i : idx) { if (c[i] == 1) { if (p < t[i]) { okk = false; break; } p -= t[i]; s++; } else if (c[i] == 2) { if (s < 1) { okk = false; break; } p += t[i]; s--; } }
            if (okk) best = max(best, s);
        } while (next_permutation(idx.begin(), idx.end()));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> t{100}; ok &= Solution().bagOfTokensScore(t, 50) == 0; }
    { vector<int> t{200,100}; ok &= Solution().bagOfTokensScore(t, 150) == 1; }
    { vector<int> t{100,200,300,400}; ok &= Solution().bagOfTokensScore(t, 200) == 2; }
    { vector<int> t{}; ok &= Solution().bagOfTokensScore(t, 5) == 0; }
    mt19937 rng(948);
    for (int it = 0; it < 200 && ok; it++) {
        int n = rng() % 5; vector<int> t(n); for (auto &x : t) x = rng() % 10; int p = rng() % 10;
        vector<int> u = t;
        if (Solution().bagOfTokensScore(t, p) != brute(u, p)) ok = false;
    }
    cout << (ok ? "OK 948" : "FAIL 948") << endl;
}
