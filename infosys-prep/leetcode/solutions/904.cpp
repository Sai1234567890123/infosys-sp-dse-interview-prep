// LC 904 Fruit Into Baskets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int totalFruit(vector<int>& fruits) {
        unordered_map<int, int> cnt;                 // fruit type -> count in window
        int best = 0, l = 0;
        for (int r = 0; r < (int)fruits.size(); r++) {
            cnt[fruits[r]]++;
            while (cnt.size() > 2) {                 // more than 2 types: shrink from left
                if (--cnt[fruits[l]] == 0) cnt.erase(fruits[l]);
                l++;
            }
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,1}, b = {0,1,2,2}, c = {1,2,3,2,2};
    ok &= sol.totalFruit(a) == 3;
    ok &= sol.totalFruit(b) == 3;
    ok &= sol.totalFruit(c) == 4;
    mt19937 rng(17);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (int& x : v) x = rng() % 4;
        int br = 0;
        for (int i = 0; i < n; i++) { set<int> s; for (int j = i; j < n; j++) { s.insert(v[j]); if (s.size() > 2) break; br = max(br, j - i + 1); } }
        if (sol.totalFruit(v) != br) ok = false;
    }
    puts(ok ? "OK 904" : "FAIL 904");
}
