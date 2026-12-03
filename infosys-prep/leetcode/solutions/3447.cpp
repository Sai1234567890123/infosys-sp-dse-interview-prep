// LC 3447 Assign Elements to Groups with Constraints
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> assignElements(vector<int>& groups, vector<int>& elements) {
        int mx = *max_element(groups.begin(), groups.end());
        vector<int> owner(mx + 1, -1);              // owner[v] = smallest element index dividing v
        for (int j = 0; j < (int)elements.size(); j++) {
            int e = elements[j];
            if (e > mx || owner[e] != -1) continue; // e's multiples already owned by an earlier divisor
            for (int m = e; m <= mx; m += e)        // sieve over multiples: harmonic sum
                if (owner[m] == -1) owner[m] = j;
        }
        vector<int> res;
        for (int g : groups) res.push_back(owner[g]);
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> g1 = {8,4,3,2,4}, e1 = {4,2}, g2 = {2,3,5,7}, e2 = {5,3,3}, g3 = {10,21,30,41}, e3 = {2,1};
    ok &= sol.assignElements(g1, e1) == vector<int>({0,0,-1,1,0});
    ok &= sol.assignElements(g2, e2) == vector<int>({-1,1,0,-1});
    ok &= sol.assignElements(g3, e3) == vector<int>({0,1,0,1});
    mt19937 rng(107);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 8 + 1, m = rng() % 8 + 1; vector<int> g(n), e(m);
        for (int& x : g) x = rng() % 30 + 1;
        for (int& x : e) x = rng() % 30 + 1;
        vector<int> br; for (int x : g) { int a = -1; for (int j = 0; j < m; j++) if (x % e[j] == 0) { a = j; break; } br.push_back(a); }
        if (sol.assignElements(g, e) != br) ok = false;
    }
    puts(ok ? "OK 3447" : "FAIL 3447");
}
