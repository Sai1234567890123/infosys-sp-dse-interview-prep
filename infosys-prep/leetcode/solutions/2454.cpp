// LC 2454 Next Greater Element IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> secondGreaterElement(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, -1);
        vector<int> s1, s2;   // s1: indices waiting for a 1st greater; s2: found one, waiting for a 2nd
        for (int j = 0; j < n; j++) {
            // whoever is in s2 and smaller than nums[j] gets its second greater now
            while (!s2.empty() && nums[s2.back()] < nums[j]) { ans[s2.back()] = nums[j]; s2.pop_back(); }
            // indices in s1 smaller than nums[j] just met their first greater: move them to s2
            int cut = s1.size();
            while (cut > 0 && nums[s1[cut - 1]] < nums[j]) cut--;
            // move the block in the same order so s2 stays decreasing from bottom to top
            s2.insert(s2.end(), s1.begin() + cut, s1.end());
            s1.resize(cut);
            s1.push_back(j);
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& a) {
    int n = a.size(); vector<int> r(n, -1);
    for (int i = 0; i < n; i++) { int c = 0; for (int j = i + 1; j < n; j++) if (a[j] > a[i] && ++c == 2) { r[i] = a[j]; break; } }
    return r;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,4,0,9,6}; if (Solution().secondGreaterElement(a) != vector<int>{9,6,6,-1,-1}) { ok = false; cout << "FAIL 2454 ex1\n"; }
    }
    {
        vector<int> a = {3,3}; if (Solution().secondGreaterElement(a) != vector<int>{-1,-1}) { ok = false; cout << "FAIL 2454 ex2\n"; }
    }
    mt19937 rng(22);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 15 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 8;
        if (Solution().secondGreaterElement(a) != brute(a)) { ok = false; cout << "FAIL 2454 brute\n"; }
    }
    if (ok) cout << "OK 2454\n";
}
