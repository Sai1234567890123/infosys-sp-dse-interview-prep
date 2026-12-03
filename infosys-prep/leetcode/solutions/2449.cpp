// LC 2449 Minimum Number of Operations to Make Arrays Similar
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long makeSimilar(vector<int>& nums, vector<int>& target) {
        // +2 / -2 never changes parity, so odd values must become odd targets and even become even.
        // Within each parity class, pairing sorted with sorted minimises the total distance.
        auto split = [](vector<int>& a, vector<int>& odd, vector<int>& even) {
            for (int x : a) (x % 2 ? odd : even).push_back(x);
            sort(odd.begin(), odd.end()); sort(even.begin(), even.end());
        };
        vector<int> no, ne, to, te;
        split(nums, no, ne); split(target, to, te);
        long long diff = 0;
        for (size_t i = 0; i < no.size(); i++) diff += abs(no[i] - to[i]);
        for (size_t i = 0; i < ne.size(); i++) diff += abs(ne[i] - te[i]);
        // one operation moves 2 up somewhere and 2 down elsewhere: it fixes 4 units of total distance
        return diff / 4;
    }
};
// ---- tests ----
long long brute(vector<int> a, vector<int> t) {   // BFS over arrays with small values
    sort(t.begin(), t.end());
    map<vector<int>, int> d; queue<vector<int>> q; d[a] = 0; q.push(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop();
        auto s = v; sort(s.begin(), s.end()); if (s == t) return d[v];
        int n = v.size();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
            auto w = v; w[i] += 2; w[j] -= 2;
            if (w[j] < -4 || w[i] > 24) continue;
            if (!d.count(w)) { d[w] = d[v] + 1; q.push(w); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{8,12,6}, b{2,14,10}; ok &= Solution().makeSimilar(a, b) == 2; }
    { vector<int> a{1,2,5}, b{4,1,3}; ok &= Solution().makeSimilar(a, b) == 1; }
    { vector<int> a{1,1,1,1,1}, b{1,1,1,1,1}; ok &= Solution().makeSimilar(a, b) == 0; }
    mt19937 rng(101);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 3; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 12;
        vector<int> t = a; int ops = rng() % 5;
        for (int k = 0; k < ops && n > 1; k++) { int i = rng() % n, j = rng() % n; if (i != j && t[j] > 2 && t[i] < 18) { t[i] += 2; t[j] -= 2; } }
        shuffle(t.begin(), t.end(), rng);
        if (Solution().makeSimilar(a, t) != brute(a, t)) ok = false;
    }
    cout << (ok ? "OK 2449" : "FAIL 2449") << "\n";
}
