// LC 984 String Without AAA or BBB
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string strWithout3a3b(int a, int b) {
        string s;
        while (a > 0 || b > 0) {
            int n = s.size();
            bool lastTwoA = n >= 2 && s[n - 1] == 'a' && s[n - 2] == 'a';
            bool lastTwoB = n >= 2 && s[n - 1] == 'b' && s[n - 2] == 'b';
            // write the letter with more copies left, unless that would make three in a row
            bool writeA = lastTwoB ? true : lastTwoA ? false : a >= b;
            if (writeA) { s += 'a'; a--; } else { s += 'b'; b--; }
        }
        return s;
    }
};
// ---- tests ----
bool valid(string s, int a, int b) {
    return count(s.begin(), s.end(), 'a') == a && count(s.begin(), s.end(), 'b') == b && (int)s.size() == a + b &&
           s.find("aaa") == string::npos && s.find("bbb") == string::npos;
}
int main() {
    bool ok = true;
    ok &= valid(Solution().strWithout3a3b(1, 2), 1, 2);
    ok &= valid(Solution().strWithout3a3b(4, 1), 4, 1);
    for (int a = 0; a <= 100 && ok; a++) for (int b = 0; b <= 100; b++)   // every input where an answer exists
        if (a <= 2 * (b + 1) && b <= 2 * (a + 1) && !valid(Solution().strWithout3a3b(a, b), a, b)) { ok = false; break; }
    cout << (ok ? "OK 984" : "FAIL 984") << "\n";
}
