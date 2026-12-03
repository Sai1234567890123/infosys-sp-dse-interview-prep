// LC 1665 Minimum Initial Energy to Finish Tasks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumEffort(vector<vector<int>>& tasks) {
        // do tasks with the largest (minimum - actual) first: they "waste" the most slack,
        // so they should run while energy is highest (exchange argument)
        sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] - a[0] > b[1] - b[0];
        });
        int need = 0, cur = 0;   // need = initial energy so far, cur = energy left now
        for (auto& t : tasks) {
            if (cur < t[1]) {    // not enough to start: top up the initial energy
                need += t[1] - cur;
                cur = t[1];
            }
            cur -= t[0];
        }
        return need;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> t{{1,2},{2,4},{4,8}}; ok &= Solution().minimumEffort(t) == 8; }
    { vector<vector<int>> t{{1,3},{2,4},{10,11},{10,12},{8,9}}; ok &= Solution().minimumEffort(t) == 32; }
    { vector<vector<int>> t{{1,7},{2,8},{3,9},{4,10},{5,11},{6,12}}; ok &= Solution().minimumEffort(t) == 27; }
    mt19937 rng(73);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> t(n);
        for (auto& v : t) { int a = 1 + rng() % 10; v = {a, a + (int)(rng() % 10)}; }
        vector<int> p(n); iota(p.begin(), p.end(), 0); int want = INT_MAX;
        do {   // for a fixed order, initial energy = max over i of (spent before i + minimum_i)
            int spent = 0, need = 0;
            for (int i : p) { need = max(need, spent + t[i][1]); spent += t[i][0]; }
            want = min(want, need);
        } while (next_permutation(p.begin(), p.end()));
        if (Solution().minimumEffort(t) != want) ok = false;
    }
    cout << (ok ? "OK 1665" : "FAIL 1665") << "\n";
}
