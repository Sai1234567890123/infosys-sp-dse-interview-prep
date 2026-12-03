// LC 453 Minimum Moves to Equal Array Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(vector<int>& nums) {
        // adding 1 to n-1 elements = subtracting 1 from one element (relative differences)
        // so every element must come down to the minimum
        long long mn = *min_element(nums.begin(), nums.end()), moves = 0;
        for (int x : nums) moves += x - mn;
        return (int)moves;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int m = 0;
    while (*max_element(a.begin(), a.end()) != *min_element(a.begin(), a.end())) {
        int mi = max_element(a.begin(), a.end()) - a.begin();
        for (int i = 0; i < (int)a.size(); i++) if (i != mi) a[i]++;
        m++;
    }
    return m;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{1,2,3},3},{{1,1,1},0}};
    for (auto& [v, e] : ex) if (Solution().minMoves(v) != e) { ok = false; printf("FAIL 453 example\n"); }
    mt19937 rng(12);
    for (int it = 0; it < 300; it++) {
        vector<int> v(rng()%6+1); for (auto& x : v) x = (int)(rng()%11) - 5;
        if (Solution().minMoves(v) != brute(v)) { ok = false; printf("FAIL 453 brute\n"); break; }
    }
    if (ok) printf("OK 453\n");
}
