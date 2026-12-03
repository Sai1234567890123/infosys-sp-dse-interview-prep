// LC 368 Largest Divisible Subset
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // after sorting, a valid subset is a chain where each element divides the next
        vector<int> len(n, 1), par(n, -1);
        int bestEnd = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (nums[i] % nums[j] == 0 && len[j] + 1 > len[i]) { len[i] = len[j] + 1; par[i] = j; }
            if (len[i] > len[bestEnd]) bestEnd = i;
        }
        vector<int> res;
        for (int i = bestEnd; i != -1; i = par[i]) res.push_back(nums[i]);   // walk back the chain
        reverse(res.begin(), res.end());
        return res;
    }
};
// ---- tests ----
bool valid(vector<int> r, vector<int>& orig) {
    for (int x : r) if (find(orig.begin(), orig.end(), x) == orig.end()) return false;
    set<int> s(r.begin(), r.end()); if (s.size() != r.size()) return false;
    for (int a : r) for (int b : r) if (a % b && b % a) return false;
    return true;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3}, b = {1,2,4,8};
    vector<int> ra = sol.largestDivisibleSubset(a); ok &= ra.size() == 2 && valid(ra, a);
    ok &= sol.largestDivisibleSubset(b) == vector<int>({1,2,4,8});
    mt19937 rng(41);
    for (int t = 0; t < 300 && ok; t++) {
        set<int> st; int n = rng() % 10 + 1; while ((int)st.size() < n) st.insert(rng() % 40 + 1);
        vector<int> v(st.begin(), st.end()); shuffle(v.begin(), v.end(), rng);
        vector<int> orig = v;
        int best = 0;
        for (int m = 1; m < (1 << n); m++) { vector<int> u; for (int i = 0; i < n; i++) if (m >> i & 1) u.push_back(v[i]); if (valid(u, orig)) best = max(best, (int)u.size()); }
        vector<int> r = sol.largestDivisibleSubset(v);
        if ((int)r.size() != best || !valid(r, orig)) ok = false;
    }
    puts(ok ? "OK 368" : "FAIL 368");
}
