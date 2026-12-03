// LC 3031 Minimum Time to Revert Word to Initial State II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTimeToInitialState(string word, int k) {
        int n = word.size();
        // z[i] = length of the longest common prefix of word and word[i..]
        vector<int> z(n, 0);
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < n && word[z[i]] == word[i + z[i]]) z[i]++;
            if (i + z[i] > r) { l = i; r = i + z[i]; }
        }
        // after t seconds the original part left is word[t*k..]; we may append anything,
        // so we only need that suffix to be a prefix of word
        for (int t = 1; (long long)t * k < n; t++)
            if (z[t * k] == n - t * k) return t;
        return (n + k - 1) / k;               // everything removed: any word can be rebuilt
    }
};
// ---- tests ----
int brute(const string& w, int k) {
    int n = w.size();
    for (int t = 1;; t++) { int p = t * k; if (p >= n) return t; if (w.compare(p, n - p, w, 0, n - p) == 0) return t; }
}
int main() {
    bool ok = true;
    ok &= Solution().minimumTimeToInitialState("abacaba", 3) == 2;
    ok &= Solution().minimumTimeToInitialState("abacaba", 4) == 1;
    ok &= Solution().minimumTimeToInitialState("abcbabcd", 2) == 4;
    if (!ok) cout << "FAIL 3031 examples\n";
    mt19937 rng(3031);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 14, k = 1 + rng() % n; string w; for (int i = 0; i < n; i++) w += char('a' + rng() % 2);
        if (Solution().minimumTimeToInitialState(w, k) != brute(w, k)) { ok = false; cout << "FAIL 3031 brute\n"; }
    }
    cout << (ok ? "OK 3031" : "FAIL 3031") << "\n";
}
