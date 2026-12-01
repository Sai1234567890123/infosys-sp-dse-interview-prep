// LC 3522 Calculate Score After Performing Instructions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long calculateScore(vector<string>& instructions, vector<int>& values) {
        int n = instructions.size();
        vector<bool> seen(n, false);
        long long score = 0;
        long long i = 0;
        while (i >= 0 && i < n && !seen[i]) {      // stop when leaving the array or revisiting
            seen[i] = true;
            if (instructions[i] == "add") { score += values[i]; i++; }
            else i += values[i];                     // jump (may be negative)
        }
        return score;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<string> i1 = {"jump","add","add","jump","add","jump"}, i2 = {"jump","add","add"}, i3 = {"jump"};
    vector<int> v1 = {2,1,3,1,-2,-3}, v2 = {3,1,1}, v3 = {0};
    ok &= sol.calculateScore(i1, v1) == 1;
    ok &= sol.calculateScore(i2, v2) == 0;
    ok &= sol.calculateScore(i3, v3) == 0;
    puts(ok ? "OK 3522" : "FAIL 3522");
}
