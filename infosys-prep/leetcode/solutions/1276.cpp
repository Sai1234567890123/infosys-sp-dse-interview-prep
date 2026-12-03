// LC 1276 Number of Burgers with No Waste of Ingredients
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> numOfBurgers(int tomatoSlices, int cheeseSlices) {
        // jumbo J, small S:  4J + 2S = T,  J + S = C  ->  J = (T - 2C) / 2,  S = C - J
        int diff = tomatoSlices - 2 * cheeseSlices;
        if (diff < 0 || diff % 2 != 0) return {};
        int jumbo = diff / 2, small = cheeseSlices - jumbo;
        if (small < 0) return {};
        return {jumbo, small};
    }
};
// ---- tests ----
vector<int> brute(int t, int c) {
    for (int j = 0; j <= c; j++) { int s = c - j; if (4*j + 2*s == t) return {j, s}; }
    return {};
}
int main() {
    bool ok = true;
    vector<tuple<int,int,vector<int>>> ex = {{16,7,{1,6}}, {17,4,{}}, {4,17,{}}};
    for (auto& [t, c, e] : ex) if (Solution().numOfBurgers(t, c) != e) { ok = false; printf("FAIL 1276 example %d %d\n", t, c); }
    mt19937 rng(2);
    for (int it = 0; it < 1000; it++) {
        int t = rng() % 60, c = rng() % 30;
        if (Solution().numOfBurgers(t, c) != brute(t, c)) { ok = false; printf("FAIL 1276 brute %d %d\n", t, c); break; }
    }
    if (ok) printf("OK 1276\n");
}
