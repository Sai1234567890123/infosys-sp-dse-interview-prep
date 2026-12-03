// LC 3137 Minimum Number of Operations to Make Word K-Periodic
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperationsToMakeKPeriodic(string word, int k) {
        int n = word.size(), blocks = n / k, best = 0;
        unordered_map<string, int> freq;               // block text -> how many blocks already equal it
        for (int i = 0; i < n; i += k) best = max(best, ++freq[word.substr(i, k)]);
        return blocks - best;                          // keep the most common block, overwrite the rest
    }
};
// ---- tests ----
int brute(const string& w, int k) {
    // try every block as the final period (a period not present needs all blocks changed, never better)
    int n = w.size(), best = INT_MAX;
    for (int j = 0; j < n; j += k) {
        int ops = 0; for (int i = 0; i < n; i += k) if (w.compare(i, k, w, j, k) != 0) ops++;
        best = min(best, ops);
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumOperationsToMakeKPeriodic("leetcodeleet", 4) == 1;
    ok &= Solution().minimumOperationsToMakeKPeriodic("leetcoleet", 2) == 3;
    mt19937 rng(18);
    for (int it = 0; it < 500 && ok; it++) {
        int k = 1 + rng() % 3, b = 1 + rng() % 6; string w(k * b, 'a');
        for (auto& c : w) c = 'a' + rng() % 2;
        if (Solution().minimumOperationsToMakeKPeriodic(w, k) != brute(w, k)) ok = false;
    }
    cout << (ok ? "OK 3137" : "FAIL 3137") << "\n";
}
