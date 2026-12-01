// LC 2780 Minimum Index of a Valid Split
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumIndex(vector<int>& nums) {
        // 1) find the dominant element with Boyer-Moore voting
        int cand = 0, votes = 0;
        for (int x : nums) {
            if (votes == 0) cand = x;
            votes += (x == cand) ? 1 : -1;
        }
        int total = count(nums.begin(), nums.end(), cand), n = nums.size();
        // 2) a split can only work for that same element; scan prefix counts
        int left = 0;
        for (int i = 0; i < n - 1; i++) {
            if (nums[i] == cand) left++;
            int right = total - left;
            if (2 * left > i + 1 && 2 * right > n - i - 1) return i;
        }
        return -1;
    }
};
// ---- tests ----
bool dom(const vector<int>& a, int l, int r, int x) { int c = 0; for (int i = l; i <= r; i++) c += a[i] == x; return 2 * c > r - l + 1; }
int brute(vector<int>& a) { int n = a.size(), d = -1;
    for (int x : a) if (dom(a, 0, n - 1, x)) d = x;
    for (int i = 0; i < n - 1; i++) if (dom(a, 0, i, d) && dom(a, i + 1, n - 1, d)) return i;
    return -1; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,2,2},{2,1,3,1,1,1,7,1,2,1},{3,3,3,3,7,2,2}}; vector<int> out = {2,4,-1};
    for (int i = 0; i < 3; i++) if (Solution().minimumIndex(in[i]) != out[i]) { ok = false; cout << "FAIL 2780 ex" << i + 1 << "\n"; }
    mt19937 rng(20);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> a(n);
        bool hasDom = false;
        while (!hasDom) { // input must have a dominant element
            for (auto& x : a) x = rng() % 2 ? 1 : rng() % 4;
            for (int x : a) if (dom(a, 0, n - 1, x)) hasDom = true;
        }
        if (Solution().minimumIndex(a) != brute(a)) { ok = false; cout << "FAIL 2780 brute\n"; }
    }
    if (ok) cout << "OK 2780\n";
}
