// LC 2410 Maximum Matching of Players With Trainers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int matchPlayersAndTrainers(vector<int>& players, vector<int>& trainers) {
        sort(players.begin(), players.end());
        sort(trainers.begin(), trainers.end());
        int i = 0;                               // weakest unmatched player
        for (int j = 0; j < (int)trainers.size() && i < (int)players.size(); j++)
            if (trainers[j] >= players[i]) i++;  // cheapest trainer that can take him
        return i;
    }
};
// ---- tests ----
int brute(const vector<int>& p, const vector<int>& t, int i, int used) {
    if (i == (int)p.size()) return 0;
    int best = brute(p, t, i + 1, used);
    for (int j = 0; j < (int)t.size(); j++)
        if (!(used >> j & 1) && p[i] <= t[j]) best = max(best, 1 + brute(p, t, i + 1, used | 1 << j));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{4,7,9}, t{8,2,5,8}; ok &= Solution().matchPlayersAndTrainers(p, t) == 2; }
    { vector<int> p{1,1,1}, t{10}; ok &= Solution().matchPlayersAndTrainers(p, t) == 1; }
    mt19937 rng(2410);
    for (int it = 0; it < 300 && ok; it++) {
        int a = 1 + rng() % 6, b = 1 + rng() % 6;
        vector<int> p(a), t(b); for (auto &x : p) x = 1 + rng() % 10; for (auto &x : t) x = 1 + rng() % 10;
        int exp = brute(p, t, 0, 0);
        if (Solution().matchPlayersAndTrainers(p, t) != exp) ok = false;
    }
    cout << (ok ? "OK 2410" : "FAIL 2410") << "\n";
}
