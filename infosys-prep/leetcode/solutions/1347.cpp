// LC 1347 Minimum Number of Steps to Make Two Strings Anagram
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSteps(string s, string t) {
        int cnt[26] = {0};
        for (char c : s) cnt[c - 'a']++;
        for (char c : t) cnt[c - 'a']--;
        int steps = 0;
        for (int x : cnt) if (x > 0) steps += x;   // letters s has more of: each needs one replaced char in t
        return steps;
    }
};
// ---- tests ----
int brute(const string& s, string t) {
    // BFS over strings t, one replacement per step (alphabet a..c)
    string key = s; sort(key.begin(), key.end());
    map<string, int> d; queue<string> q; d[t] = 0; q.push(t);
    while (!q.empty()) {
        string u = q.front(); q.pop();
        string su = u; sort(su.begin(), su.end());
        if (su == key) return d[u];
        for (int i = 0; i < (int)u.size(); i++) for (char c = 'a'; c <= 'c'; c++) {
            string v = u; v[i] = c; if (!d.count(v)) { d[v] = d[u] + 1; q.push(v); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minSteps("bab", "aba") == 1;
    ok &= Solution().minSteps("leetcode", "practice") == 5;
    ok &= Solution().minSteps("anagram", "mangaar") == 0;
    mt19937 rng(12);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; string s(n, 'a'), t(n, 'a');
        for (auto& c : s) c = 'a' + rng() % 3;
        for (auto& c : t) c = 'a' + rng() % 3;
        if (Solution().minSteps(s, t) != brute(s, t)) ok = false;
    }
    cout << (ok ? "OK 1347" : "FAIL 1347") << "\n";
}
