// LC 2155 All Divisions With the Highest Score of a Binary Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxScoreIndices(vector<int>& nums) {
        int n = nums.size();
        int score = count(nums.begin(), nums.end(), 1);   // split at 0: all ones are on the right
        int best = score;
        vector<int> ans{0};
        for (int i = 1; i <= n; i++) {
            score += nums[i - 1] == 0 ? 1 : -1;            // nums[i-1] moves to the left side
            if (score > best) { best = score; ans = {i}; }
            else if (score == best) ans.push_back(i);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a) {
    int n = a.size(); vector<int> sc(n + 1);
    for (int i = 0; i <= n; i++) { int s = 0; for (int j = 0; j < i; j++) s += a[j] == 0; for (int j = i; j < n; j++) s += a[j] == 1; sc[i] = s; }
    int m = *max_element(sc.begin(), sc.end()); vector<int> r; for (int i = 0; i <= n; i++) if (sc[i] == m) r.push_back(i); return r;
}
int main() {
    bool ok = true;
    { vector<int> a{0,0,1,0}; ok &= Solution().maxScoreIndices(a) == vector<int>({2,4}); }
    { vector<int> a{0,0,0}; ok &= Solution().maxScoreIndices(a) == vector<int>({3}); }
    { vector<int> a{1,1}; ok &= Solution().maxScoreIndices(a) == vector<int>({0}); }
    if (!ok) cout << "FAIL 2155 examples\n";
    mt19937 rng(2155);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % 2;
        if (Solution().maxScoreIndices(a) != brute(a)) { ok = false; cout << "FAIL 2155 brute\n"; }
    }
    cout << (ok ? "OK 2155" : "FAIL 2155") << "\n";
}
