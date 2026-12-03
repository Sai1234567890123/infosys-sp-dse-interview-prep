// LC 826 Most Profit Assigning Work
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfitAssignment(vector<int>& difficulty, vector<int>& profit, vector<int>& worker) {
        int n = difficulty.size();
        vector<pair<int,int>> jobs(n);                 // (difficulty, profit)
        for (int i = 0; i < n; i++) jobs[i] = {difficulty[i], profit[i]};
        sort(jobs.begin(), jobs.end());
        sort(worker.begin(), worker.end());
        int i = 0, best = 0, total = 0;               // best = max profit among jobs this worker can do
        for (int w : worker) {                        // workers in increasing ability
            while (i < n && jobs[i].first <= w) best = max(best, jobs[i++].second);
            total += best;
        }
        return total;
    }
};
// ---- tests ----
int brute(const vector<int>& d, const vector<int>& p, const vector<int>& w) {
    int t = 0;
    for (int x : w) { int b = 0; for (int i = 0; i < (int)d.size(); i++) if (d[i] <= x) b = max(b, p[i]); t += b; }
    return t;
}
int main() {
    bool ok = true;
    { vector<int> d{2,4,6,8,10}, p{10,20,30,40,50}, w{4,5,6,7}; ok &= Solution().maxProfitAssignment(d, p, w) == 100; }
    { vector<int> d{85,47,57}, p{24,66,99}, w{40,25,25}; ok &= Solution().maxProfitAssignment(d, p, w) == 0; }
    mt19937 rng(23);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8; vector<int> d(n), p(n), w(m);
        for (int i = 0; i < n; i++) { d[i] = 1 + rng() % 10; p[i] = 1 + rng() % 10; }
        for (auto& x : w) x = 1 + rng() % 12;
        auto d2 = d, p2 = p, w2 = w;
        if (Solution().maxProfitAssignment(d2, p2, w2) != brute(d, p, w)) ok = false;
    }
    cout << (ok ? "OK 826" : "FAIL 826") << "\n";
}
