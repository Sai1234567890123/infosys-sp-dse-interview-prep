// LC 3449 Maximize the Minimum Game Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // can every gameScore reach at least X within m moves?
    bool can(vector<int>& p, long long m, long long X) {
        int n = p.size();
        long long moves = 0, carry = 0;          // carry = visits index i already got while bouncing at i-1
        for (int i = 0; i < n; i++) {
            long long need = (X + p[i] - 1) / p[i] - carry;   // visits still needed at i
            if (i == n - 1 && need <= 0) break;              // last index already satisfied: stop here
            moves++; need--;                                 // step onto i
            if (need > 0) {                                  // bounce i -> i+1 -> i, need times
                moves += 2 * need;
                carry = need;                                // each bounce also visits i+1
            } else carry = 0;
            if (moves > m) return false;
        }
        return true;
    }
public:
    long long maxScore(vector<int>& points, int m) {
        // binary search the answer: a larger target never needs fewer moves
        long long lo = 0, hi = (long long)m * *max_element(points.begin(), points.end()) + 1;
        while (hi - lo > 1) {
            long long mid = lo + (hi - lo) / 2;
            if (can(points, m, mid)) lo = mid; else hi = mid;
        }
        return lo;
    }
};
// ---- tests ----
long long bestB;
void walk(vector<int>& p, int pos, int left, vector<long long>& sc) {
    bestB = max(bestB, *min_element(sc.begin(), sc.end()));
    if (!left) return;
    for (int d : {-1, 1}) {
        int q = pos + d; if (q < 0 || q >= (int)p.size()) continue;
        sc[q] += p[q]; walk(p, q, left - 1, sc); sc[q] -= p[q];
    }
}
int main() {
    bool ok = true;
    { vector<int> p = {2,4}; if (Solution().maxScore(p, 3) != 4) { ok = false; cout << "FAIL 3449 ex1\n"; } }
    { vector<int> p = {1,2,3}; if (Solution().maxScore(p, 5) != 2) { ok = false; cout << "FAIL 3449 ex2\n"; } }
    mt19937 rng(34);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 4 + 2, m = rng() % 12 + 1; vector<int> p(n); for (auto& x : p) x = rng() % 6 + 1;
        vector<long long> sc(n, 0); bestB = 0;
        sc[0] += p[0]; walk(p, 0, m - 1, sc);      // the first move must go to index 0
        if (Solution().maxScore(p, m) != bestB) { ok = false; cout << "FAIL 3449 brute\n"; }
    }
    { vector<int> p(50000); for (auto& x : p) x = rng() % 1000000 + 1; Solution().maxScore(p, 1000000000); }
    if (ok) cout << "OK 3449\n";
}
