// LC 856 Score of Parentheses
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int scoreOfParentheses(string s) {
        int score = 0, depth = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') depth++;
            else {
                depth--;
                // only an innermost "()" scores; each enclosing pair doubles it
                if (s[i - 1] == '(') score += 1 << depth;
            }
        }
        return score;
    }
};
// ---- tests ----
int brute(const string& s, int l, int r) {     // score of balanced s[l..r) by the definition
    int res = 0;
    for (int i = l; i < r; ) {
        int d = 0, j = i;
        do { d += s[j] == '(' ? 1 : -1; j++; } while (d > 0);
        res += (j - i == 2) ? 1 : 2 * brute(s, i + 1, j - 1);   // "()" or "(A)"
        i = j;
    }
    return res;
}
string gen(mt19937& rng, int pairs) {           // random balanced string
    if (pairs == 0) return "";
    int inside = rng() % pairs;
    return "(" + gen(rng, inside) + ")" + gen(rng, pairs - 1 - inside);
}
int main() {
    bool ok = true;
    ok &= Solution().scoreOfParentheses("()") == 1;
    ok &= Solution().scoreOfParentheses("(())") == 2;
    ok &= Solution().scoreOfParentheses("()()") == 2;
    if (!ok) { cout << "FAIL 856 examples\n"; return 0; }
    mt19937 rng(53);
    for (int it = 0; it < 500; it++) {
        string s = gen(rng, 1 + rng() % 25);
        if (Solution().scoreOfParentheses(s) != brute(s, 0, s.size())) { cout << "FAIL 856 brute\n"; return 0; }
    }
    cout << "OK 856\n";
}
