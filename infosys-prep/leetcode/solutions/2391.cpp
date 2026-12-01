// LC 2391 Minimum Amount of Time to Collect Garbage
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int garbageCollection(vector<string>& garbage, vector<int>& travel) {
        int n = garbage.size(), total = 0;
        int last[3] = {0, 0, 0};             // last house that has M, P, G
        string types = "MPG";
        for (int i = 0; i < n; i++) {
            total += garbage[i].size();       // every unit takes one minute to pick
            for (int t = 0; t < 3; t++)
                if (garbage[i].find(types[t]) != string::npos) last[t] = i;
        }
        vector<int> pre(n, 0);                // pre[i] = time to drive from house 0 to house i
        for (int i = 1; i < n; i++) pre[i] = pre[i - 1] + travel[i - 1];
        for (int t = 0; t < 3; t++) total += pre[last[t]]; // each truck drives only as far as needed
        return total;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<string> g1 = {"G","P","GP","GG"}, g2 = {"MMM","PGM","GP"};
    vector<int> t1 = {2,4,3}, t2 = {3,10};
    if (Solution().garbageCollection(g1, t1) != 21) { ok = false; cout << "FAIL 2391 ex1\n"; }
    if (Solution().garbageCollection(g2, t2) != 37) { ok = false; cout << "FAIL 2391 ex2\n"; }
    if (ok) cout << "OK 2391\n";
}
