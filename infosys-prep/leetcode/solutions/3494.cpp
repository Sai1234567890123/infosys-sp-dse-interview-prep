// LC 3494 Find the Minimum Amount of Time to Brew Potions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minTime(vector<int>& skill, vector<int>& mana) {
        int n = skill.size(), m = mana.size();
        vector<long long> pre(n + 1, 0);              // pre[i] = skill[0] + ... + skill[i-1]
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + skill[i];
        vector<long long> fin(n, 0);                  // fin[i] = when wizard i finishes the previous potion
        for (int j = 0; j < m; j++) {
            // potion j starts at s; wizard i gets it at s + pre[i]*mana[j], which must be >= fin[i]
            long long s = 0;
            for (int i = 0; i < n; i++) s = max(s, fin[i] - pre[i] * mana[j]);
            for (int i = 0; i < n; i++) fin[i] = s + pre[i + 1] * mana[j];
        }
        return fin[n - 1];
    }
};
// ---- tests ----
long long brute(vector<int>& sk, vector<int>& mn) {   // try start times 0,1,2,... until no wizard is busy
    int n = sk.size(); vector<long long> fin(n, 0);
    for (int x : mn) {
        for (long long s = 0;; s++) {
            long long t = s; bool good = true;
            for (int i = 0; i < n; i++) { if (t < fin[i]) { good = false; break; } t += (long long)sk[i] * x; }
            if (good) { t = s; for (int i = 0; i < n; i++) { t += (long long)sk[i] * x; fin[i] = t; } break; }
        }
    }
    return fin[n - 1];
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,5,2,4}, b = {5,1,4,2}, c = {1,1,1}, d = {1,1,1}, e = {1,2,3,4}, f = {1,2};
    ok &= sol.minTime(a, b) == 110;
    ok &= sol.minTime(c, d) == 5;
    ok &= sol.minTime(e, f) == 21;
    mt19937 rng(3494);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 5 + 1, m = rng() % 5 + 1; vector<int> s(n), mm(m);
        for (int& x : s) x = rng() % 6 + 1;
        for (int& x : mm) x = rng() % 6 + 1;
        if (sol.minTime(s, mm) != brute(s, mm)) ok = false;
    }
    puts(ok ? "OK 3494" : "FAIL 3494");
}
