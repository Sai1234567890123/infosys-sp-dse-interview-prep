// LC 912 Sort an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> tmp;
    void mergeSort(vector<int>& a, int l, int r) {   // sorts a[l..r]
        if (l >= r) return;
        int m = l + (r - l) / 2;
        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++]; // take the smaller head
        while (i <= m) tmp[k++] = a[i++];
        while (j <= r) tmp[k++] = a[j++];
        for (k = l; k <= r; k++) a[k] = tmp[k];
    }
public:
    vector<int> sortArray(vector<int>& nums) {
        tmp.assign(nums.size(), 0);
        mergeSort(nums, 0, (int)nums.size() - 1);
        return nums;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> in = {{5,2,3,1},{5,1,1,2,0,0}}, out = {{1,2,3,5},{0,0,1,1,2,5}};
    for (int i = 0; i < 2; i++) if (Solution().sortArray(in[i]) != out[i]) { ok = false; cout << "FAIL 912 ex" << i + 1 << "\n"; }
    mt19937 rng(38);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 50 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 101) - 50;
        vector<int> e = a; sort(e.begin(), e.end());
        if (Solution().sortArray(a) != e) { ok = false; cout << "FAIL 912 brute\n"; }
    }
    if (ok) cout << "OK 912\n";
}
