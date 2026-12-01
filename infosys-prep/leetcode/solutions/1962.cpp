// LC 1962 Remove Stones to Minimize the Total
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minStoneSum(vector<int>& piles, int k) {
        priority_queue<int> pq(piles.begin(), piles.end());   // max-heap
        int total = accumulate(piles.begin(), piles.end(), 0);
        while (k--) {
            int x = pq.top(); pq.pop();
            total -= x / 2;                                    // removing floor(x/2) from the largest pile
            pq.push(x - x / 2);
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<int> p, int k) { // try every pile at each step (exhaustive, tiny)
    if (k == 0) return accumulate(p.begin(), p.end(), 0);
    int best = INT_MAX;
    for (size_t i = 0; i < p.size(); i++) { auto q = p; q[i] -= q[i] / 2; best = min(best, brute(q, k - 1)); }
    return best;
}
int main() {
    bool ok = true;
    vector<int> a = {5,4,9}, b = {4,3,6,7};
    if (Solution().minStoneSum(a, 2) != 12) { ok = false; cout << "FAIL 1962 ex1\n"; }
    if (Solution().minStoneSum(b, 3) != 12) { ok = false; cout << "FAIL 1962 ex2\n"; }
    mt19937 rng(3);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 1, k = rng() % 4 + 1; vector<int> p(n); for (auto& x : p) x = rng() % 30 + 1;
        auto q = p;
        if (Solution().minStoneSum(q, k) != brute(p, k)) { ok = false; cout << "FAIL 1962 brute\n"; }
    }
    if (ok) cout << "OK 1962\n";
}
