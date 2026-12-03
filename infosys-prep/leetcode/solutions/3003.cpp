// LC 3003 Maximize the Number of Partitions After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPartitionsAfterOperations(string s, int k) {
        int n = s.size();
        // state of a greedy scan: finished partitions, letter mask and size of the open partition
        struct St { int num, mask, cnt; };
        auto step = [&](St& st, char ch) {
            int b = 1 << (ch - 'a');
            if (st.mask & b) return;
            if (st.cnt + 1 <= k) { st.mask |= b; st.cnt++; }
            else { st.num++; st.mask = b; st.cnt = 1; }      // close the partition, start a new one
        };
        vector<St> L(n), R(n);
        St cur{0, 0, 0};
        for (int i = 0; i < n; i++) { L[i] = cur; step(cur, s[i]); }           // L[i]: scan of s[0..i-1]
        cur = {0, 0, 0};
        for (int i = n - 1; i >= 0; i--) { R[i] = cur; step(cur, s[i]); }      // R[i]: scan of s[i+1..] from the right
        // greedy from the left and from the right give the same (minimum) number of partitions,
        // so the suffix after i can be described by the right-to-left scan
        int best = 0;
        for (int i = 0; i < n; i++) {                       // change s[i] (or keep it) and glue the two sides
            int seg = L[i].num + R[i].num + 2;               // open left part + open right part, s[i] joins one
            int tot = __builtin_popcount(L[i].mask | R[i].mask);
            if (L[i].cnt == k && R[i].cnt == k && tot < 26)
                seg++;                                       // a fresh letter at i becomes its own partition
            else if (min(tot + 1, 26) <= k)
                seg--;                                       // both open parts and s[i] fit in one partition
            best = max(best, seg);
        }
        return best;
    }
};
// ---- tests ----
int parts(const string& s, int k) {
    int num = 1, mask = 0;
    for (char c : s) { int b = 1 << (c - 'a'); if (!(mask & b)) { if (__builtin_popcount(mask) == k) { num++; mask = 0; } mask |= b; } }
    return num;
}
int brute(string s, int k) {
    int best = parts(s, k);
    for (size_t i = 0; i < s.size(); i++) { char o = s[i]; for (char c = 'a'; c <= 'z'; c++) { s[i] = c; best = max(best, parts(s, k)); } s[i] = o; }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().maxPartitionsAfterOperations("accca", 2) != 3) ok = false;
    if (Solution().maxPartitionsAfterOperations("aabaab", 3) != 1) ok = false;
    if (Solution().maxPartitionsAfterOperations("xxyz", 1) != 4) ok = false;
    mt19937 rng(71);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 12, a = 1 + rng() % 5, k = 1 + rng() % 5;
        if (it % 50 == 0) { a = 26; k = 1 + rng() % 26; n = 1 + rng() % 40; }
        string s; for (int i = 0; i < n; i++) s += char('a' + rng() % a);
        if (brute(s, k) != Solution().maxPartitionsAfterOperations(s, k)) { ok = false; cout << "mismatch " << s << " " << k << "\n"; }
    }
    cout << (ok ? "OK 3003" : "FAIL 3003") << "\n";
}
