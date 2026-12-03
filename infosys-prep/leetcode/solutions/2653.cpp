// LC 2653 Sliding Subarray Beauty
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getSubarrayBeauty(vector<int>& nums, int k, int x) {
        int cnt[101] = {0};                 // counting array, value v stored at v + 50
        vector<int> res;
        for (int i = 0; i < (int)nums.size(); i++) {
            cnt[nums[i] + 50]++;
            if (i >= k) cnt[nums[i - k] + 50]--;   // slide: remove element leaving the window
            if (i >= k - 1) {
                int seen = 0, beauty = 0;
                for (int v = 0; v < 50; v++) {     // scan negatives only, smallest first
                    seen += cnt[v];
                    if (seen >= x) { beauty = v - 50; break; }
                }
                res.push_back(beauty);
            }
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a, int k, int x) {
    vector<int> r;
    for (int i = 0; i + k <= (int)a.size(); i++) { vector<int> w(a.begin()+i, a.begin()+i+k); sort(w.begin(), w.end()); r.push_back(w[x-1] < 0 ? w[x-1] : 0); }
    return r;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int,vector<int>>> ex = {{{1,-1,-3,-2,3},3,2,{-1,-2,-2}},{{-1,-2,-3,-4,-5},2,2,{-1,-2,-3,-4}},{{-3,1,2,-3,0,-3},2,1,{-3,0,-3,-3,-3}}};
    for (auto& [v, k, x, e] : ex) if (Solution().getSubarrayBeauty(v, k, x) != e) { ok = false; printf("FAIL 2653 example\n"); }
    mt19937 rng(8);
    for (int it = 0; it < 500; it++) {
        int n = rng()%12+1, k = rng()%n+1, x = rng()%k+1; vector<int> v(n); for (auto& y : v) y = (int)(rng()%101) - 50;
        if (Solution().getSubarrayBeauty(v, k, x) != brute(v, k, x)) { ok = false; printf("FAIL 2653 brute\n"); break; }
    }
    if (ok) printf("OK 2653\n");
}
