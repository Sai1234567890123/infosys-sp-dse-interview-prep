// LC 2593 Find Score of an Array After Marking All Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long findScore(vector<int>& nums) {
        int n = nums.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // process by (value, index): smallest first, leftmost on ties
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums[a] != nums[b] ? nums[a] < nums[b] : a < b; });
        vector<char> marked(n, 0);
        long long score = 0;
        for (int i : idx) {
            if (marked[i]) continue;
            score += nums[i];
            marked[i] = 1;
            if (i > 0) marked[i - 1] = 1;       // mark neighbours
            if (i + 1 < n) marked[i + 1] = 1;
        }
        return score;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    int n = a.size(); vector<char> m(n, 0); long long s = 0;
    while (true) {
        int b = -1; for (int i = 0; i < n; i++) if (!m[i] && (b < 0 || a[i] < a[b])) b = i;
        if (b < 0) break;
        s += a[b]; m[b] = 1;
        if (b) m[b - 1] = 1;
        if (b + 1 < n) m[b + 1] = 1;
    }
    return s;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,4,5,2}; if (Solution().findScore(a) != 7) { ok = false; cout << "FAIL 2593 ex1\n"; } }
    { vector<int> a{2,3,5,1,3,2}; if (Solution().findScore(a) != 5) { ok = false; cout << "FAIL 2593 ex2\n"; } }
    mt19937 rng(10);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 5 + 1;
        if (Solution().findScore(a) != brute(a)) { ok = false; cout << "FAIL 2593 brute\n"; break; }
    }
    if (ok) cout << "OK 2593\n";
}
