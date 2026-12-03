// LC 2910 Minimum Number of Groups to Create a Valid Assignment
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minGroupsForValidAssignment(vector<int>& balls) {
        unordered_map<int, int> cnt;
        for (int x : balls) cnt[x]++;
        int mn = INT_MAX;
        for (auto& [v, f] : cnt) mn = min(mn, f);
        // every box has size k or k+1, and k can be at most the smallest frequency
        for (int k = mn; k >= 1; k--) {
            int total = 0;
            bool ok = true;
            for (auto& [v, f] : cnt) {
                int g = (f + k) / (k + 1);          // fewest boxes of size <= k+1
                if ((long long)g * k > f) { ok = false; break; }   // not enough balls to give each box k
                total += g;
            }
            if (ok) return total;                   // largest valid k gives fewest boxes
        }
        return (int)balls.size();
    }
};
// ---- tests ----
int brute(vector<int> a) {
    map<int, int> cnt;
    for (int x : a) cnt[x]++;
    int best = INT_MAX, n = a.size();
    for (int k = 1; k <= n; k++) {           // box sizes in {k, k+1}
        int total = 0; bool ok = true;
        for (auto& [v, f] : cnt) {
            int found = -1;
            for (int g = 1; g <= f; g++) if (g * k <= f && f <= g * (k + 1)) { found = g; break; }
            if (found < 0) { ok = false; break; }
            total += found;
        }
        if (ok) best = min(best, total);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,3,2,3}; int r = Solution().minGroupsForValidAssignment(a); if (r != 2) { ok = false; cout << "FAIL 2910 ex1 got " << r << "\n"; } }
    { vector<int> a{10,10,10,3,1,1}; int r = Solution().minGroupsForValidAssignment(a); if (r != 4) { ok = false; cout << "FAIL 2910 ex2 got " << r << "\n"; } }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 30, m = 1 + rng() % 5;
        vector<int> a(n); for (auto& x : a) x = rng() % m;
        int r = Solution().minGroupsForValidAssignment(a), b = brute(a);
        if (r != b) { ok = false; cout << "FAIL 2910 brute got " << r << " want " << b << "\n"; }
    }
    cout << (ok ? "OK 2910" : "FAIL 2910") << "\n";
}
