// LC 3577 Count the Number of Computer Unlocking Permutations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countPermutations(vector<int>& complexity) {
        const long long MOD = 1e9 + 7;
        long long ans = 1;
        for (int i = 1; i < (int)complexity.size(); i++) {
            // computer 0 must be strictly easier than every other one,
            // otherwise the smallest-complexity computer can never be unlocked
            if (complexity[i] <= complexity[0]) return 0;
            ans = ans * i % MOD;                   // (n-1)! orders of computers 1..n-1
        }
        return (int)ans;
    }
};
// ---- tests ----
// brute: try all permutations of 1..n-1; computer i unlockable if some unlocked j<i has complexity[j]<complexity[i]
int brute(vector<int> c) {
    int n = c.size(); vector<int> p; for (int i = 1; i < n; i++) p.push_back(i);
    int cnt = 0;
    do {
        vector<bool> un(n, false); un[0] = true; bool good = true;
        for (int x : p) { bool can = false; for (int j = 0; j < x; j++) if (un[j] && c[j] < c[x]) can = true; if (!can) { good = false; break; } un[x] = true; }
        cnt += good;
    } while (next_permutation(p.begin(), p.end()));
    return cnt;
}
int main() {
    bool ok = true;
    { vector<int> c{1,2,3}; ok &= Solution().countPermutations(c) == 2; }
    { vector<int> c{3,3,3,4,4,4}; ok &= Solution().countPermutations(c) == 0; }
    mt19937 rng(1);
    for (int t = 0; t < 300 && ok; t++) {
        int n = 2 + rng() % 6; vector<int> c(n); for (auto& x : c) x = 1 + rng() % 4;
        if (Solution().countPermutations(c) != brute(c)) { ok = false; }
    }
    puts(ok ? "OK 3577" : "FAIL 3577");
}
