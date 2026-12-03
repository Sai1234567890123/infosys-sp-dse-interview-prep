// LC 8 String to Integer (atoi)
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int myAtoi(string s) {
        int i = 0, n = s.size(), sign = 1;
        while (i < n && s[i] == ' ') i++;                    // 1. skip leading spaces
        if (i < n && (s[i] == '+' || s[i] == '-')) {         // 2. optional sign
            if (s[i] == '-') sign = -1;
            i++;
        }
        long long v = 0;
        while (i < n && isdigit(s[i])) {                     // 3. read digits
            v = v * 10 + (s[i] - '0');
            if (sign * v > INT_MAX) return INT_MAX;          // 4. clamp early, before overflow
            if (sign * v < INT_MIN) return INT_MIN;
            i++;
        }
        return (int)(sign * v);
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    ok &= sol.myAtoi("42") == 42;
    ok &= sol.myAtoi("   -042") == -42;
    ok &= sol.myAtoi("1337c0d3") == 1337;
    ok &= sol.myAtoi("0-1") == 0;
    ok &= sol.myAtoi("words and 987") == 0;
    ok &= sol.myAtoi("-91283472332") == INT_MIN;
    ok &= sol.myAtoi("2147483648") == INT_MAX;
    ok &= sol.myAtoi("") == 0;
    ok &= sol.myAtoi("+-12") == 0;
    puts(ok ? "OK 8" : "FAIL 8");
}
