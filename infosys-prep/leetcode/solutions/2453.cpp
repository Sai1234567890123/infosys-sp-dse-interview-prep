// LC 2453 Destroy Sequential Targets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int destroyTargets(vector<int>& nums, int space) {
        // a seed v destroys every target with the same remainder mod space that is >= v
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x % space]++;
        int bestCnt = 0, bestSeed = INT_MAX;
        for (int x : nums) {
            int c = cnt[x % space];             // the smallest value of a class destroys the whole class
            if (c > bestCnt || (c == bestCnt && x < bestSeed)) { bestCnt = c; bestSeed = x; }
        }
        return bestSeed;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{3,7,8,1,1,5}; if (s.destroyTargets(a, 2) != 1) ok = false; }
    { vector<int> a{1,3,5,2,4,6}; if (s.destroyTargets(a, 2) != 1) ok = false; }
    { vector<int> a{6,2,5}; if (s.destroyTargets(a, 100) != 2) ok = false; }
    mt19937 rng(11);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1, sp = rng() % 6 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 20 + 1;
        int bc = -1, bs = 0;
        for (int v : a) { int c = 0; for (int y : a) if (y >= v && (y - v) % sp == 0) c++; if (c > bc || (c == bc && v < bs)) { bc = c; bs = v; } }
        if (s.destroyTargets(a, sp) != bs) ok = false;
    }
    puts(ok ? "OK 2453" : "FAIL 2453");
}
