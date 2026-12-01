// LC 1310 XOR Queries of a Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> xorQueries(vector<int>& arr, vector<vector<int>>& queries) {
        int n = arr.size();
        vector<int> px(n + 1, 0);                    // px[i] = arr[0] ^ ... ^ arr[i-1]
        for (int i = 0; i < n; i++) px[i + 1] = px[i] ^ arr[i];
        vector<int> res;
        for (auto& q : queries) res.push_back(px[q[1] + 1] ^ px[q[0]]);   // common prefix cancels
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,3,4,8}, b = {4,8,2,10};
    vector<vector<int>> qa = {{0,1},{1,2},{0,3},{3,3}}, qb = {{2,3},{1,3},{0,0},{0,3}};
    ok &= sol.xorQueries(a, qa) == vector<int>({2,7,14,8});
    ok &= sol.xorQueries(b, qb) == vector<int>({8,0,4,4});
    puts(ok ? "OK 1310" : "FAIL 1310");
}
