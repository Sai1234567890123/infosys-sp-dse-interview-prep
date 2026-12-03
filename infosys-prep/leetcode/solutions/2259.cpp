// LC 2259 Remove Digit From Number to Maximize Result
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeDigit(string number, char digit) {
        int n = number.size(), last = -1;
        for (int i = 0; i < n; i++) {
            if (number[i] != digit) continue;
            last = i;
            // removing it lets a bigger digit move left -> best possible, stop at the first such spot
            if (i + 1 < n && number[i + 1] > digit) break;
        }
        // otherwise removing the last occurrence keeps the larger prefix longest
        return number.substr(0, last) + number.substr(last + 1);
    }
};
// ---- tests ----
string brute(const string& s, char d) {
    string best = "";
    for (size_t i = 0; i < s.size(); i++) if (s[i] == d) { string t = s.substr(0, i) + s.substr(i + 1); if (t > best) best = t; }
    return best;   // all candidates have equal length, so string compare = numeric compare
}
int main() {
    bool ok = true;
    ok &= Solution().removeDigit("123", '3') == "12";
    ok &= Solution().removeDigit("1231", '1') == "231";
    ok &= Solution().removeDigit("551", '5') == "51";
    mt19937 rng(2259);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 8; string s; for (int k = 0; k < n; k++) s += char('1' + rng() % 3);
        char d = s[rng() % n];
        if (Solution().removeDigit(s, d) != brute(s, d)) ok = false;
    }
    cout << (ok ? "OK 2259" : "FAIL 2259") << "\n";
}
