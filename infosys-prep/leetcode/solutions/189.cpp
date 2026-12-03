// LC 189 Rotate Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;                                        // rotating by n changes nothing
        // [A | B] with |B| = k  ->  reverse all: [B^r | A^r]  ->  reverse each part: [B | A]
        reverse(nums.begin(), nums.end());
        reverse(nums.begin(), nums.begin() + k);
        reverse(nums.begin() + k, nums.end());
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, vector<int> want, const char* tag) {
        Solution().rotate(a, k);
        if (a != want) { ok = false; cout << "FAIL 189 " << tag << "\n"; }
    };
    chk({1,2,3,4,5,6,7}, 3, {5,6,7,1,2,3,4}, "ex1");
    chk({-1,-100,3,99}, 2, {3,99,-1,-100}, "ex2");
    mt19937 rng(109);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10, k = rng() % 30;
        vector<int> a(n); for (auto& x : a) x = (int)(rng() % 100) - 50;
        vector<int> want = a;
        for (int s = 0; s < k; s++) { int last = want.back(); want.pop_back(); want.insert(want.begin(), last); }   // one step at a time
        chk(a, k, want, "brute");
    }
    cout << (ok ? "OK 189" : "FAIL 189") << "\n";
}
