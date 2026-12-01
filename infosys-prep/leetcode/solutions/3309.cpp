// LC 3309 Maximum Possible Number by Binary Concatenation
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int bitLen(int x) { int b = 0; while (x) { b++; x >>= 1; } return b; }
public:
    int maxGoodNumber(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int best = 0;
        do {   // only 3! = 6 orders: try them all
            int v = 0;
            for (int x : nums) v = (v << bitLen(x)) | x;   // append x's binary digits
            best = max(best, v);
        } while (next_permutation(nums.begin(), nums.end()));
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{1,2,3}; if (s.maxGoodNumber(a) != 30) ok = false; }
    { vector<int> a{2,8,16}; if (s.maxGoodNumber(a) != 1296) ok = false; }
    mt19937 rng(30);
    auto bin = [](int x) { string r; while (x) { r += char('0' + (x & 1)); x >>= 1; } reverse(r.begin(), r.end()); return r; };
    for (int t = 0; t < 500 && ok; t++) {
        vector<int> a(3); for (auto &x : a) x = rng() % 127 + 1;
        vector<int> p{0,1,2}; long long e = 0;
        do { string str = bin(a[p[0]]) + bin(a[p[1]]) + bin(a[p[2]]); e = max(e, stoll(str, nullptr, 2)); } while (next_permutation(p.begin(), p.end()));
        if (s.maxGoodNumber(a) != e) ok = false;
    }
    puts(ok ? "OK 3309" : "FAIL 3309");
}
