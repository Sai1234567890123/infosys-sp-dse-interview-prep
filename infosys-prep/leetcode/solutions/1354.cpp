// LC 1354 Construct Target Array With Multiple Sums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPossible(vector<int>& target) {
        // Work backwards: the largest value was the one written last, and it was the old total.
        // So old value = largest - (sum of the others). Repeat until everything is 1.
        priority_queue<long long> pq(target.begin(), target.end());
        long long sum = 0;
        for (int x : target) sum += x;
        while (true) {
            long long x = pq.top(); pq.pop();
            long long rest = sum - x;
            if (x == 1 || rest == 1) return true;      // all ones, or [x, 1] can always be built
            if (rest == 0 || x <= rest) return false;   // single element > 1, or old value would be <= 0
            // subtract rest many times at once (x may stay the max for a long while)
            long long old = x % rest;
            if (old == 0) return false;
            sum = rest + old;
            pq.push(old);
        }
    }
};
// ---- tests ----
bool brute(vector<int>& t) {   // forward search over arrays that stay below the target
    int n = t.size(); set<vector<int>> seen; vector<int> s(n, 1); queue<vector<int>> q; q.push(s); seen.insert(s);
    while (!q.empty()) {
        auto a = q.front(); q.pop(); if (a == t) return true;
        long long sum = accumulate(a.begin(), a.end(), 0LL);
        for (int i = 0; i < n; i++) { if (sum > t[i]) continue; auto b = a; b[i] = sum; if (seen.insert(b).second) q.push(b); }
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> t{9,3,5}; ok &= Solution().isPossible(t) == true; }
    { vector<int> t{1,1,1,2}; ok &= Solution().isPossible(t) == false; }
    { vector<int> t{8,5}; ok &= Solution().isPossible(t) == true; }
    { vector<int> t{1}; ok &= Solution().isPossible(t) == true; }
    { vector<int> t{2}; ok &= Solution().isPossible(t) == false; }
    { vector<int> t{1, 1000000000}; ok &= Solution().isPossible(t) == true; }
    mt19937 rng(101);
    int trues = 0;
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 3; vector<int> t(n); for (auto& x : t) x = 1 + rng() % 25;
        bool want = brute(t); trues += want;
        if (Solution().isPossible(t) != want) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1354" : "FAIL 1354") << " (true cases: " << trues << ")\n";
}
