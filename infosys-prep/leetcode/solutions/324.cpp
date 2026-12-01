// LC 324 Wiggle Sort II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void wiggleSort(vector<int>& nums) {
        int n = nums.size();
        vector<int> s = nums;
        sort(s.begin(), s.end());
        int mid = (n + 1) / 2;                     // size of the smaller half
        // fill both halves from their large end so equal middle values end up far apart
        int a = mid - 1, b = n - 1;
        for (int i = 0; i < n; i++)
            nums[i] = (i % 2 == 0) ? s[a--] : s[b--]; // even: smaller half, odd: larger half
    }
};
// ---- tests ----
bool wiggle(const vector<int>& a) { for (size_t i = 1; i < a.size(); i++) if (i % 2 ? !(a[i] > a[i - 1]) : !(a[i] < a[i - 1])) return false; return true; }
bool samePerm(vector<int> a, vector<int> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,5,1,1,6,4},{1,3,2,2,3,1}};
    for (int i = 0; i < 2; i++) { vector<int> a = in[i]; Solution().wiggleSort(a); if (!wiggle(a) || !samePerm(a, in[i])) { ok = false; cout << "FAIL 324 ex" << i + 1 << "\n"; } }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) { // build a random valid wiggle array, shuffle, re-sort
        int n = rng() % 12 + 1; vector<int> a(n); a[0] = rng() % 5;
        for (int i = 1; i < n; i++) a[i] = i % 2 ? a[i - 1] + 1 + rng() % 3 : a[i - 1] - 1 - rng() % 3;
        shuffle(a.begin(), a.end(), rng); vector<int> b = a; Solution().wiggleSort(b);
        if (!wiggle(b) || !samePerm(a, b)) { ok = false; cout << "FAIL 324 random\n"; }
    }
    if (ok) cout << "OK 324\n";
}
