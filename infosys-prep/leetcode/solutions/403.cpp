// LC 403 Frog Jump
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        unordered_map<int, int> idx;                   // position -> stone index
        for (int i = 0; i < n; i++) idx[stones[i]] = i;
        // can[i] = set of jump sizes that can land on stone i
        vector<unordered_set<int>> can(n);
        can[0].insert(0);                              // so the first jump is 0+1 = 1
        for (int i = 0; i < n; i++)
            for (int k : can[i])
                for (int step = k - 1; step <= k + 1; step++) {
                    if (step <= 0) continue;           // only forward jumps
                    long long target = (long long)stones[i] + step;   // long long: stones go up to 2^31-1
                    if (target > stones[n - 1]) continue;
                    auto it = idx.find((int)target);
                    if (it != idx.end()) can[it->second].insert(step);
                }
        return !can[n - 1].empty();
    }
};
// ---- tests ----
bool brute(vector<int>& s, int i, int k) {
    if (i == (int)s.size() - 1) return true;
    for (int j = i + 1; j < (int)s.size(); j++) { int d = s[j] - s[i]; if (d >= k-1 && d <= k+1 && d > 0 && brute(s, j, d)) return true; }
    return false;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,bool>> ex = {{{0,1,3,5,6,8,12,17},true},{{0,1,2,3,4,8,9,11},false}};
    for (auto& [v, e] : ex) if (Solution().canCross(v) != e) { ok = false; printf("FAIL 403 example\n"); }
    mt19937 rng(28);
    for (int it = 0; it < 500; it++) {
        set<int> s{0}; int n = rng()%9+2; while ((int)s.size() < n) s.insert(rng()%20+1);
        vector<int> v(s.begin(), s.end());
        if (Solution().canCross(v) != brute(v, 0, 0)) { ok = false; printf("FAIL 403 brute\n"); break; }
    }
    vector<int> big = {0, 1, 2147483647};
    if (Solution().canCross(big)) { ok = false; printf("FAIL 403 big\n"); }
    if (ok) printf("OK 403\n");
}
