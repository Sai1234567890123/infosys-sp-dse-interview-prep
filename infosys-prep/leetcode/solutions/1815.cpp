// LC 1815 Maximum Number of Groups Getting Fresh Donuts
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int k;
    vector<int> cnt;                       // cnt[r] = groups with size % k == r still unplaced
    unordered_map<long long, int> memo;
    // best number of happy groups among the unplaced ones; s = donuts served so far mod k
    int dfs(int s) {
        long long key = 0;
        for (int r = 1; r < k; r++) key = key * 31 + cnt[r];   // counts <= 30, base 31 encoding
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        int best = 0;
        for (int r = 1; r < k; r++) {
            if (cnt[r] == 0) continue;
            cnt[r]--;
            best = max(best, (s == 0 ? 1 : 0) + dfs((s + r) % k));  // next group is happy iff s == 0
            cnt[r]++;
        }
        return memo[key] = best;           // s is determined by the counts, so key needs only counts
    }
public:
    int maxHappyGroups(int batchSize, vector<int>& groups) {
        k = batchSize;
        if (k == 1) return groups.size();
        cnt.assign(k, 0);
        for (int g : groups) cnt[g % k]++;
        int ans = cnt[0];                  // multiples of k never leave leftovers: always happy
        cnt[0] = 0;
        for (int r = 1; r < k - r; r++) {  // pair r with k-r: the second of each pair restores s = 0
            int p = min(cnt[r], cnt[k - r]);
            ans += p; cnt[r] -= p; cnt[k - r] -= p;
        }
        if (k % 2 == 0) { ans += cnt[k / 2] / 2; cnt[k / 2] %= 2; }
        memo.clear();
        return ans + dfs(0);
    }
};
// ---- tests ----
int brute(int b, vector<int> g) {
    sort(g.begin(), g.end());
    int best = 0;
    do {
        long long s = 0; int h = 0;
        for (int x : g) { if (s % b == 0) h++; s += x; }
        best = max(best, h);
    } while (next_permutation(g.begin(), g.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> g{1,2,3,4,5,6}; int r = Solution().maxHappyGroups(3, g); if (r != 4) { ok = false; cout << "ex1 " << r << "\n"; } }
    { vector<int> g{1,3,2,5,2,2,1,6}; int r = Solution().maxHappyGroups(4, g); if (r != 4) { ok = false; cout << "ex2 " << r << "\n"; } }
    mt19937 rng(7);
    for (int it = 0; it < 400 && ok; it++) {
        int b = 1 + rng() % 9, n = 1 + rng() % 8;
        vector<int> g(n); for (auto &x : g) x = 1 + rng() % 20;
        int e = brute(b, g), r = Solution().maxHappyGroups(b, g);
        if (e != r) { ok = false; cout << "brute mismatch b=" << b << " got " << r << " exp " << e << "\n"; }
    }
    cout << (ok ? "OK 1815" : "FAIL 1815") << "\n";
}
