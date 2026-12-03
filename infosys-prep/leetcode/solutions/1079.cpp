// LC 1079 Letter Tile Possibilities
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of non-empty sequences that can still be built from the remaining counts
    int dfs(array<int,26>& cnt) {
        int total = 0;
        for (int c = 0; c < 26; c++) {
            if (cnt[c] == 0) continue;
            cnt[c]--;                    // choose letter c for the next position (each letter once per level)
            total += 1 + dfs(cnt);       // the sequence ending here, plus all its extensions
            cnt[c]++;                    // backtrack
        }
        return total;
    }
public:
    int numTilePossibilities(string tiles) {
        array<int,26> cnt{};
        for (char ch : tiles) cnt[ch - 'A']++;
        return dfs(cnt);
    }
};
// ---- tests ----
int brute(string t) {   // collect every arrangement of every subset in a set
    int n = t.size(); set<string> all;
    for (int mask = 1; mask < (1 << n); mask++) {
        string s; for (int i = 0; i < n; i++) if (mask >> i & 1) s += t[i];
        sort(s.begin(), s.end()); do all.insert(s); while (next_permutation(s.begin(), s.end()));
    }
    return all.size();
}
int main() {
    bool ok = true;
    ok &= Solution().numTilePossibilities("AAB") == 8;
    ok &= Solution().numTilePossibilities("AAABBC") == 188;
    ok &= Solution().numTilePossibilities("V") == 1;
    if (!ok) { cout << "FAIL 1079 examples\n"; return 0; }
    mt19937 rng(127);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 7, k = 1 + rng() % 4; string t(n, 'A'); for (auto& c : t) c = 'A' + rng() % k;
        if (Solution().numTilePossibilities(t) != brute(t)) { cout << "FAIL 1079 brute\n"; return 0; }
    }
    cout << "OK 1079\n";
}
