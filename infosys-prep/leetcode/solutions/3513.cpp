// LC 3513 Number of Unique XOR Triplets I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;                       // n=1: {1}; n=2: {1,2}
        // with all of 1..n (n >= 3) every value below the next power of two is reachable
        int b = 32 - __builtin_clz(n);              // bit length of n
        return 1 << b;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2}, b = {3,1,2};
    ok &= sol.uniqueXorTriplets(a) == 2;
    ok &= sol.uniqueXorTriplets(b) == 4;
    for (int n = 1; n <= 40 && ok; n++) {
        vector<int> v(n); iota(v.begin(), v.end(), 1);
        set<int> s;
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) for (int k = j; k < n; k++) s.insert(v[i] ^ v[j] ^ v[k]);
        if (sol.uniqueXorTriplets(v) != (int)s.size()) ok = false;
    }
    puts(ok ? "OK 3513" : "FAIL 3513");
}
