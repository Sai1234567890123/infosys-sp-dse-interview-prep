// LC 2193 Minimum Number of Moves to Make Palindrome
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMovesToMakePalindrome(string s) {
        int moves = 0;
        while (s.size() > 1) {
            int j = s.size() - 1;
            while (s[j] != s[0]) j--;                 // rightmost partner of the first char
            if (j == 0) {
                // s[0] has no partner: it is the odd middle char; it needs to travel to the centre
                moves += s.size() / 2;
                s.erase(s.begin());
            } else {
                moves += s.size() - 1 - j;           // swaps to bring s[j] to the right end
                s.erase(j, 1);
                s.erase(s.begin());                  // the outer pair is fixed; shrink
            }
        }
        return moves;
    }
};
// ---- tests ----
int brute(string s) {   // BFS over adjacent swaps
    map<string,int> d; queue<string> q; d[s] = 0; q.push(s);
    while (!q.empty()) { string u = q.front(); q.pop(); string r = u; reverse(r.begin(), r.end()); if (r == u) return d[u];
        for (size_t i = 0; i + 1 < u.size(); i++) { string v = u; swap(v[i], v[i + 1]); if (!d.count(v)) { d[v] = d[u] + 1; q.push(v); } } }
    return -1;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.minMovesToMakePalindrome("aabb") == 2;
    ok &= sol.minMovesToMakePalindrome("letelt") == 2;
    mt19937 rng(2193);
    for (int t = 0; t < 300 && ok; t++) {
        int h = rng() % 4; string s; for (int i = 0; i < h; i++) { char c = 'a' + rng() % 3; s += c; s += c; }
        if (rng() % 2 || s.empty()) s += 'a' + rng() % 3;
        shuffle(s.begin(), s.end(), rng);
        if (sol.minMovesToMakePalindrome(s) != brute(s)) { ok = false; cout << s << "\n"; }
    }
    puts(ok ? "OK 2193" : "FAIL 2193");
}
