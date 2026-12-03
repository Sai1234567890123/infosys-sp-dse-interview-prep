// LC 1419 Minimum Number of Frogs Croaking
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minNumberOfFrogs(string croakOfFrogs) {
        const string word = "croak";
        int cnt[5] = {0};          // cnt[k] = how many times letter word[k] has appeared so far
        int active = 0, best = 0;  // frogs currently in the middle of a croak
        for (char ch : croakOfFrogs) {
            int k = word.find(ch);
            cnt[k]++;
            if (k > 0 && cnt[k] > cnt[k - 1]) return -1;   // a letter came before its predecessor
            if (k == 0) best = max(best, ++active);          // 'c' starts a croak
            else if (k == 4) active--;                       // 'k' ends one; that frog is free again
        }
        return active == 0 ? best : -1;                      // every croak must be finished
    }
};
// ---- tests ----
// brute: assign each letter to one of F frogs, each frog's letters must spell croak croak ...
int bestF;
bool dfs(const string& s, int i, vector<int>& st, int used) {
    if (used >= bestF) return false;
    if (i == (int)s.size()) { for (int x : st) if (x) return false; bestF = used; return true; }
    int k = string("croak").find(s[i]); bool any = false;
    for (int f = 0; f < used; f++) if (st[f] == k) { st[f] = (k + 1) % 5; any |= dfs(s, i + 1, st, used); st[f] = k; }
    if (k == 0) { st.push_back(1); any |= dfs(s, i + 1, st, used + 1); st.pop_back(); }
    return any;
}
int brute(const string& s) { bestF = 100; vector<int> st; dfs(s, 0, st, 0); return bestF == 100 ? -1 : bestF; }
int main() {
    bool ok = true;
    ok &= Solution().minNumberOfFrogs("croakcroak") == 1;
    ok &= Solution().minNumberOfFrogs("crcoakroak") == 2;
    ok &= Solution().minNumberOfFrogs("croakcrook") == -1;
    mt19937 rng(89);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 3; vector<int> pos(m, 0); string s;
        while (true) {   // interleave m croaks randomly
            vector<int> alive; for (int f = 0; f < m; f++) if (pos[f] < 5) alive.push_back(f);
            if (alive.empty()) break;
            int f = alive[rng() % alive.size()]; s += "croak"[pos[f]++];
        }
        if (rng() % 3 == 0) s[rng() % s.size()] = "croak"[rng() % 5];   // sometimes break it
        if (rng() % 5 == 0) s.pop_back();
        if (s.empty()) continue;
        if (Solution().minNumberOfFrogs(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    cout << (ok ? "OK 1419" : "FAIL 1419") << "\n";
}
