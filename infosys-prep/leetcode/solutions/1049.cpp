// LC 1049 Last Stone Weight II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lastStoneWeightII(vector<int>& stones) {
        int total = accumulate(stones.begin(), stones.end(), 0);
        int half = total / 2;
        // can[s] = some subset of stones sums to s (0/1 knapsack)
        vector<char> can(half + 1, 0);
        can[0] = 1;
        for (int w : stones)
            for (int s = half; s >= w; s--)   // go downwards so each stone is used once
                if (can[s - w]) can[s] = 1;
        for (int s = half; s >= 0; s--)
            if (can[s]) return total - 2 * s;   // the two groups differ by total - 2s
        return total;
    }
};
// ---- tests ----
int brute(vector<int> a) {   // every smash outcome, exhaustive
    if (a.size() <= 1) return a.empty() ? 0 : a[0];
    int best = INT_MAX;
    for (size_t i = 0; i < a.size(); i++) for (size_t j = i + 1; j < a.size(); j++) {
        vector<int> w; for (size_t k = 0; k < a.size(); k++) if (k != i && k != j) w.push_back(a[k]);
        if (a[i] != a[j]) w.push_back(abs(a[i] - a[j]));
        best = min(best, brute(w));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,7,4,1,8,1}; if (Solution().lastStoneWeightII(a) != 1) { ok = false; cout << "FAIL 1049 ex1\n"; } }
    { vector<int> a{31,26,33,21,40}; if (Solution().lastStoneWeightII(a) != 5) { ok = false; cout << "FAIL 1049 ex2\n"; } }
    mt19937 rng(7);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 12 + 1;
        if (Solution().lastStoneWeightII(a) != brute(a)) { ok = false; cout << "FAIL 1049 brute\n"; break; }
    }
    if (ok) cout << "OK 1049\n";
}
