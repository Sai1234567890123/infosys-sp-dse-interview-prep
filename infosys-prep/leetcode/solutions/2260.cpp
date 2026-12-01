// LC 2260 Minimum Consecutive Cards to Pick Up
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumCardPickup(vector<int>& cards) {
        unordered_map<int, int> last;   // value -> last index seen
        int best = INT_MAX;
        for (int i = 0; i < (int)cards.size(); i++) {
            auto it = last.find(cards[i]);
            // the closest earlier equal card gives the shortest window ending at i
            if (it != last.end()) best = min(best, i - it->second + 1);
            last[cards[i]] = i;
        }
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
int brute(vector<int> a) { int n = a.size(), b = -1; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[i] == a[j] && (b < 0 || j - i + 1 < b)) b = j - i + 1; return b; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().minimumCardPickup(a); if (r != exp) { ok = false; printf("FAIL 2260 got %d exp %d\n", r, exp); } };
    chk({3,4,2,3,4,7}, 4); chk({1,0,5,3}, -1);
    mt19937 rng(21);
    for (int t = 0; t < 400; t++) { int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 8; chk(a, brute(a)); }
    if (ok) puts("OK 2260");
}
