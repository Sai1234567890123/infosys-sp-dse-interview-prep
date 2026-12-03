// LC 969 Pancake Sorting
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> pancakeSort(vector<int>& arr) {
        vector<int> res;
        for (int size = arr.size(); size > 1; size--) {
            // put the largest of arr[0..size-1] (which is the value 'size') at position size-1
            int pos = find(arr.begin(), arr.begin() + size, size) - arr.begin();
            if (pos == size - 1) continue;                 // already in place
            if (pos > 0) {                                 // flip it to the front
                reverse(arr.begin(), arr.begin() + pos + 1);
                res.push_back(pos + 1);
            }
            reverse(arr.begin(), arr.begin() + size);      // flip it to the back
            res.push_back(size);
        }
        return res;
    }
};
// ---- tests ----
bool check(vector<int> a, const vector<int>& flips) {
    if (flips.size() > 10 * a.size()) return false;
    for (int k : flips) { if (k < 1 || k > (int)a.size()) return false; reverse(a.begin(), a.begin() + k); }
    return is_sorted(a.begin(), a.end());
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,2,4,1},{1,2,3}};
    for (int i = 0; i < 2; i++) { vector<int> a = in[i]; if (!check(in[i], Solution().pancakeSort(a))) { ok = false; cout << "FAIL 969 ex" << i + 1 << "\n"; } }
    { vector<int> a = {1,2,3}; if (!Solution().pancakeSort(a).empty()) { ok = false; cout << "FAIL 969 ex2 not empty\n"; } }
    mt19937 rng(24);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> a(n); iota(a.begin(), a.end(), 1); shuffle(a.begin(), a.end(), rng);
        vector<int> b = a;
        if (!check(a, Solution().pancakeSort(b))) { ok = false; cout << "FAIL 969 random\n"; }
    }
    if (ok) cout << "OK 969\n";
}
