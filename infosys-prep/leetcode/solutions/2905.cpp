// LC 2905 Find Indices With Index and Value Difference II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findIndices(vector<int>& nums, int indexDifference, int valueDifference) {
        int n = nums.size();
        int mnIdx = 0, mxIdx = 0;                 // index of min / max among nums[0 .. j - indexDifference]
        for (int j = indexDifference; j < n; j++) {
            int i = j - indexDifference;          // newly allowed partner index
            if (nums[i] < nums[mnIdx]) mnIdx = i;
            if (nums[i] > nums[mxIdx]) mxIdx = i;
            // the farthest value from nums[j] is either the min or the max
            if (nums[j] - nums[mnIdx] >= valueDifference) return {mnIdx, j};
            if (nums[mxIdx] - nums[j] >= valueDifference) return {mxIdx, j};
        }
        return {-1, -1};
    }
};
// ---- tests ----
bool exists(const vector<int>& a, int id, int vd) {
    int n = a.size();
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (abs(i - j) >= id && llabs((long long)a[i] - a[j]) >= vd) return true;
    return false;
}
bool valid(const vector<int>& a, int id, int vd, vector<int> r) {
    if (r == vector<int>{-1, -1}) return !exists(a, id, vd);
    int n = a.size();
    return r.size() == 2 && r[0] >= 0 && r[0] < n && r[1] >= 0 && r[1] < n && abs(r[0] - r[1]) >= id && llabs((long long)a[r[0]] - a[r[1]]) >= vd;
}
int main() {
    bool ok = true;
    { vector<int> a{5,1,4,1}; ok &= valid(a, 2, 4, Solution().findIndices(a, 2, 4)); }
    { vector<int> a{2,1}; ok &= valid(a, 0, 0, Solution().findIndices(a, 0, 0)); }
    { vector<int> a{1,2,3}; ok &= Solution().findIndices(a, 2, 4) == vector<int>({-1,-1}); }
    mt19937 rng(40);
    for (int it = 0; it < 800 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = rng() % 10;
        int id = rng() % 6, vd = rng() % 11;
        if (!valid(a, id, vd, Solution().findIndices(a, id, vd))) ok = false;
    }
    cout << (ok ? "OK 2905" : "FAIL 2905") << "\n";
}
