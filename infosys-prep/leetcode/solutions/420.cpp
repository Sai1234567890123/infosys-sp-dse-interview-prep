// LC 420 Strong Password Checker
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int strongPasswordChecker(string password) {
        int n = password.size();
        bool lo = false, up = false, dg = false;
        for (char c : password) {
            if (islower(c)) lo = true;
            else if (isupper(c)) up = true;
            else if (isdigit(c)) dg = true;
        }
        int missing = !lo + !up + !dg;             // character classes still needed
        if (n < 6) return max(missing, 6 - n);      // inserts can fix classes and runs at the same time

        // runs of 3+ equal chars: a run of length L needs L/3 replacements
        int replace = 0, mod0 = 0, mod1 = 0;
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && password[j] == password[i]) j++;
            int L = j - i;
            if (L >= 3) {
                replace += L / 3;
                if (L % 3 == 0) mod0++;             // 1 deletion saves 1 replacement
                else if (L % 3 == 1) mod1++;        // 2 deletions save 1 replacement
            }
            i = j;
        }
        if (n <= 20) return max(missing, replace);  // replacements can also add missing classes

        int del = n - 20;                           // forced deletions; spend them where they save most
        int left = del;
        int use = min(left, mod0);       replace -= use;      left -= use;
        use = min(left, 2 * mod1);       replace -= use / 2;  left -= use;
        replace -= left / 3;                        // every 3 more deletions save one replacement
        return del + max(missing, max(replace, 0));
    }
};
// ---- tests ----
// brute 1 (short strings): multi-source BFS from all strong strings over alphabet {a,b,A,1}, length <= 9.
// Steps are reversible (insert<->delete, replace<->replace) so distance from a string = distance to it.
const string AL = "abA1";
unordered_map<string,int> distMap;
bool strong(const string& s) {
    if (s.size() < 6 || s.size() > 20) return false;
    bool lo = 0, up = 0, dg = 0;
    for (char c : s) { lo |= islower(c) > 0; up |= isupper(c) > 0; dg |= isdigit(c) > 0; }
    for (size_t i = 2; i < s.size(); i++) if (s[i] == s[i-1] && s[i] == s[i-2]) return false;
    return lo && up && dg;
}
void buildBFS(int maxLen) {
    vector<string> all{""};
    for (int len = 1; len <= maxLen; len++) {
        vector<string> nxt;
        for (auto& s : all) if ((int)s.size() == len - 1) for (char c : AL) nxt.push_back(s + c);
        for (auto& s : nxt) all.push_back(s);
    }
    deque<string> q;
    for (auto& s : all) if (strong(s)) { distMap[s] = 0; q.push_back(s); }
    while (!q.empty()) {
        string s = q.front(); q.pop_front(); int d = distMap[s];
        vector<string> nb;
        for (size_t i = 0; i < s.size(); i++) { string t = s; t.erase(i, 1); nb.push_back(t); }
        for (size_t i = 0; i < s.size(); i++) for (char c : AL) if (c != s[i]) { string t = s; t[i] = c; nb.push_back(t); }
        if ((int)s.size() < maxLen) for (size_t i = 0; i <= s.size(); i++) for (char c : AL) { string t = s; t.insert(t.begin() + i, c); nb.push_back(t); }
        for (auto& t : nb) if (!distMap.count(t)) { distMap[t] = d + 1; q.push_back(t); }
    }
}
// brute 2 (long strings, n > 20): try every split of the forced deletions over the runs (knapsack DP)
int bruteLong(const string& s) {
    int n = s.size();
    bool lo = 0, up = 0, dg = 0;
    for (char c : s) { lo |= islower(c) > 0; up |= isupper(c) > 0; dg |= isdigit(c) > 0; }
    int missing = !lo + !up + !dg, del = n - 20;
    vector<int> runs;
    for (int i = 0; i < n;) { int j = i; while (j < n && s[j] == s[i]) j++; if (j - i >= 3) runs.push_back(j - i); i = j; }
    // dp[d] = min replacements using exactly d deletions inside runs (rest go to other chars or anywhere)
    vector<int> dp(del + 1, INT_MAX / 2); dp[0] = 0;
    for (int L : runs) {
        vector<int> nd(del + 1, INT_MAX / 2);
        for (int d = 0; d <= del; d++) if (dp[d] < INT_MAX / 2)
            for (int x = 0; x <= L && d + x <= del; x++) nd[d + x] = min(nd[d + x], dp[d] + (L - x) / 3);
        dp = nd;
    }
    int best = INT_MAX;
    for (int d = 0; d <= del; d++) best = min(best, dp[d]);   // leftover deletions taken from non-run chars or runs
    return del + max(missing, best);
}
int main() {
    bool ok = true;
    ok &= Solution().strongPasswordChecker("a") == 5;
    ok &= Solution().strongPasswordChecker("aA1") == 3;
    ok &= Solution().strongPasswordChecker("1337C0d3") == 0;
    buildBFS(9);
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {          // short strings, length 1..8
        int n = 1 + rng() % 8; string s;
        for (int i = 0; i < n; i++) s += AL[rng() % (rng() % 2 ? 4 : 2)];
        if (Solution().strongPasswordChecker(s) != distMap[s]) { ok = false; cout << "mismatch short " << s << "\n"; }
    }
    for (int it = 0; it < 500 && ok; it++) {          // long strings, length 21..50, lots of runs
        int n = 21 + rng() % 30; string s;
        while ((int)s.size() < n) { char c = "aA1.!"[rng() % 5]; int r = 1 + rng() % 7; s += string(r, c); }
        s.resize(n);
        if (Solution().strongPasswordChecker(s) != bruteLong(s)) { ok = false; cout << "mismatch long " << s << "\n"; }
    }
    cout << (ok ? "OK 420" : "FAIL 420") << "\n";
}
