// LC 2836 Maximize Value of Function in a Ball Passing Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long getMaxFunctionValue(vector<int>& receiver, long long k) {
        int n = receiver.size();
        // Binary lifting, one level at a time:
        // jump[i] = player after 2^b passes from i, gain[i] = sum of the 2^b receivers on the way.
        vector<int> jump(receiver);
        vector<long long> gain(receiver.begin(), receiver.end());
        vector<int> pos(n);
        vector<long long> score(n);
        for (int i = 0; i < n; i++) { pos[i] = i; score[i] = i; }   // the starter counts too
        for (long long rem = k; rem > 0; rem >>= 1) {
            if (rem & 1)                                  // this power of two is part of k
                for (int i = 0; i < n; i++) { score[i] += gain[pos[i]]; pos[i] = jump[pos[i]]; }
            // double the jump length: 2^b -> 2^(b+1)
            vector<int> nj(n); vector<long long> ng(n);
            for (int i = 0; i < n; i++) { nj[i] = jump[jump[i]]; ng[i] = gain[i] + gain[jump[i]]; }
            jump.swap(nj); gain.swap(ng);
        }
        return *max_element(score.begin(), score.end());
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> r = {2,0,1}; if (Solution().getMaxFunctionValue(r, 4) != 6) { ok = false; cout << "FAIL 2836 ex1\n"; } }
    { vector<int> r = {1,1,1,2,3}; if (Solution().getMaxFunctionValue(r, 3) != 10) { ok = false; cout << "FAIL 2836 ex2\n"; } }
    mt19937 rng(35);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> r(n); for (auto& x : r) x = rng() % n; long long k = rng() % 40 + 1;
        long long best = 0;
        for (int s = 0; s < n; s++) { long long sc = s; int c = s; for (long long j = 0; j < k; j++) { c = r[c]; sc += c; } best = max(best, sc); }
        if (Solution().getMaxFunctionValue(r, k) != best) { ok = false; cout << "FAIL 2836 brute\n"; }
    }
    { vector<int> r(100000); for (auto& x : r) x = rng() % 100000; Solution().getMaxFunctionValue(r, 10000000000LL); }
    if (ok) cout << "OK 2836\n";
}
