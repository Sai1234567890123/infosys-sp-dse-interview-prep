// LC 1968 Array With Elements Not Equal to Average of Neighbors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        // swap each pair (1,2), (3,4), ... => small, big, small, big, ... (zig-zag)
        // every middle element is then a local max or local min, so it cannot be the average
        for (int i = 1; i + 1 < (int)a.size(); i += 2) swap(a[i], a[i + 1]);
        return a;
    }
};
// ---- tests ----
bool valid(vector<int> in, vector<int> out) {
    vector<int> x = in, y = out; sort(x.begin(), x.end()); sort(y.begin(), y.end()); if (x != y) return false;
    for (int i = 1; i + 1 < (int)out.size(); i++) if (2 * out[i] == out[i - 1] + out[i + 1]) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}; ok &= valid(a, Solution().rearrangeArray(a)); }
    { vector<int> a{6,2,0,9,7}; ok &= valid(a, Solution().rearrangeArray(a)); }
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 10; set<int> s; while ((int)s.size() < n) s.insert(rng() % 30);
        vector<int> a(s.begin(), s.end()); shuffle(a.begin(), a.end(), rng);
        if (!valid(a, Solution().rearrangeArray(a))) ok = false;
    }
    cout << (ok ? "OK 1968" : "FAIL 1968") << "\n";
}
