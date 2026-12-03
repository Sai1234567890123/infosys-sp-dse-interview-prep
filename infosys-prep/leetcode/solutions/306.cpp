// LC 306 Additive Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // add two non-negative decimal strings (avoids overflow for 35 digits)
    static string addStr(const string& a, const string& b) {
        string r; int i = a.size() - 1, j = b.size() - 1, c = 0;
        while (i >= 0 || j >= 0 || c) {
            int x = c + (i >= 0 ? a[i--] - '0' : 0) + (j >= 0 ? b[j--] - '0' : 0);
            r += char('0' + x % 10); c = x / 10;
        }
        reverse(r.begin(), r.end());
        return r;
    }
public:
    bool isAdditiveNumber(string num) {
        int n = num.size();
        for (int i = 1; i < n; i++) {                  // first number = num[0..i)
            if (i > 1 && num[0] == '0') break;
            for (int j = i + 1; j < n; j++) {          // second number = num[i..j)
                if (j - i > 1 && num[i] == '0') break;
                string a = num.substr(0, i), b = num.substr(i, j - i);
                int p = j;
                while (p < n) {                        // the rest is forced by the first two
                    string c = addStr(a, b);
                    if (num.compare(p, c.size(), c) != 0) break;
                    p += c.size(); a = b; b = c;
                }
                if (p == n) return true;
            }
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    ok &= s.isAdditiveNumber("112358") == true;
    ok &= s.isAdditiveNumber("199100199") == true;
    ok &= s.isAdditiveNumber("1023") == false;
    ok &= s.isAdditiveNumber("101") == true;
    ok &= s.isAdditiveNumber("12") == false;
    ok &= s.isAdditiveNumber("000") == true;
    cout << (ok ? "OK 306" : "FAIL 306") << endl;
}
