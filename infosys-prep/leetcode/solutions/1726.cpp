// LC 1726 Tuple with Same Product
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int tupleSameProduct(vector<int>& nums) {
        unordered_map<int, int> prodCnt;        // product -> number of unordered pairs
        int n = nums.size(), res = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int c = prodCnt[nums[i] * nums[j]]++;
                res += 8 * c;                   // new pair matches each earlier pair, 8 orderings each
            }
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,3,4,6}, b = {1,2,4,5,10};
    ok &= sol.tupleSameProduct(a) == 8;
    ok &= sol.tupleSameProduct(b) == 16;
    mt19937 rng(43);
    for (int t = 0; t < 200 && ok; t++) {
        int n = rng() % 8 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 20 + 1);
        vector<int> v(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng);
        int br = 0;
        for (int a1 = 0; a1 < n; a1++) for (int b1 = 0; b1 < n; b1++) for (int c1 = 0; c1 < n; c1++) for (int d1 = 0; d1 < n; d1++) {
            set<int> idx = {a1, b1, c1, d1};
            if (idx.size() == 4 && v[a1] * v[b1] == v[c1] * v[d1]) br++;
        }
        if (sol.tupleSameProduct(v) != br) ok = false;
    }
    puts(ok ? "OK 1726" : "FAIL 1726");
}
