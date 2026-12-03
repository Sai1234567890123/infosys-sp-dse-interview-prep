// LC 2071 Maximum Number of Tasks You Can Assign
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTaskAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength) {
        sort(tasks.begin(), tasks.end());
        sort(workers.begin(), workers.end());
        int n = tasks.size(), m = workers.size();
        // can the k easiest tasks be done by the k strongest workers?
        auto can = [&](int k) {
            multiset<int> ws(workers.end() - k, workers.end());
            int p = pills;
            for (int i = k - 1; i >= 0; i--) {             // hardest of the k tasks first
                auto strongest = prev(ws.end());
                if (*strongest >= tasks[i]) { ws.erase(strongest); continue; }   // no pill needed
                if (p == 0) return false;
                // weakest worker who can do it with a pill (saves stronger workers for later)
                auto it = ws.lower_bound(tasks[i] - strength);
                if (it == ws.end()) return false;
                ws.erase(it); p--;
            }
            return true;
        };
        int lo = 0, hi = min(n, m);
        while (lo < hi) {                                  // largest k with can(k)
            int mid = (lo + hi + 1) / 2;
            if (can(mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int bruteRec(vector<int>& t, vector<int>& w, vector<char>& used, int i, int pills, int s) {
    if (i == (int)t.size()) return 0;
    int best = bruteRec(t, w, used, i + 1, pills, s);     // skip task i
    for (int j = 0; j < (int)w.size(); j++) if (!used[j]) {
        used[j] = 1;
        if (w[j] >= t[i]) best = max(best, 1 + bruteRec(t, w, used, i + 1, pills, s));
        else if (pills > 0 && (long long)w[j] + s >= t[i]) best = max(best, 1 + bruteRec(t, w, used, i + 1, pills - 1, s));
        used[j] = 0;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> t{3,2,1}, w{0,3,3}; ok &= Solution().maxTaskAssign(t, w, 1, 1) == 3; }
    { vector<int> t{5,4}, w{0,0,0}; ok &= Solution().maxTaskAssign(t, w, 1, 5) == 1; }
    { vector<int> t{10,15,30}, w{0,10,10,10,10}; ok &= Solution().maxTaskAssign(t, w, 3, 10) == 2; }
    if (!ok) { cout << "FAIL 2071 examples\n"; return 0; }
    mt19937 rng(59);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 5, m = 1 + rng() % 5; vector<int> t(n), w(m);
        for (auto &x : t) x = rng() % 10;
        for (auto &x : w) x = rng() % 10;
        int p = rng() % (m + 1), s = rng() % 6;
        vector<char> used(m, 0); vector<int> t2 = t, w2 = w;
        int exp = bruteRec(t, w, used, 0, p, s);
        if (Solution().maxTaskAssign(t2, w2, p, s) != exp) { cout << "FAIL 2071 brute\n"; return 0; }
    }
    cout << "OK 2071\n";
}
