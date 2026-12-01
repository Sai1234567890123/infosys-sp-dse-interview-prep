// LC 2177 Find Three Consecutive Integers That Sum to a Given Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> sumOfThree(long long num) {
        // (x-1) + x + (x+1) = 3x, so num must be divisible by 3
        if (num % 3 != 0) return {};
        long long x = num / 3;
        return {x - 1, x, x + 1};
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.sumOfThree(33) == vector<long long>({10,11,12});
    ok &= sol.sumOfThree(4).empty();
    ok &= sol.sumOfThree(0) == vector<long long>({-1,0,1});
    puts(ok ? "OK 2177" : "FAIL 2177");
}
