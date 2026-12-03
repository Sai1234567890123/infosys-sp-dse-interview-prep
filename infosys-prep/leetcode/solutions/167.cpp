// LC 167 Two Sum II - Input Array Is Sorted
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0, r = numbers.size() - 1;
        while (l < r) {
            int s = numbers[l] + numbers[r];
            if (s == target) return {l + 1, r + 1};   // 1-indexed answer
            if (s < target) l++;                       // need a bigger sum
            else r--;                                  // need a smaller sum
        }
        return {};
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,vector<int>>> ex = {{{2,7,11,15},9,{1,2}},{{2,3,4},6,{1,3}},{{-1,0},-1,{1,2}}};
    for (auto& [v, t, e] : ex) if (Solution().twoSum(v, t) != e) { ok = false; printf("FAIL 167 example\n"); }
    mt19937 rng(20);
    for (int it = 0; it < 500; it++) {   // validity check: any pair that hits target is accepted
        vector<int> v(rng()%10+2); for (auto& x : v) x = (int)(rng()%21)-10; sort(v.begin(), v.end());
        int a = rng()%v.size(), b; do b = rng()%v.size(); while (b == a); int t = v[a] + v[b];
        auto r = Solution().twoSum(v, t);
        if (r.size() != 2 || r[0] < 1 || r[0] >= r[1] || r[1] > (int)v.size() || v[r[0]-1] + v[r[1]-1] != t) { ok = false; printf("FAIL 167 brute\n"); break; }
    }
    if (ok) printf("OK 167\n");
}
