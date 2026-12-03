// LC 76 Minimum Window Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string minWindow(string s, string t) {
        int need[128] = {0};
        for (char c : t) need[(int)c]++;
        int missing = t.size();          // characters of t not yet covered by the window
        int bestL = 0, bestLen = INT_MAX, l = 0;
        for (int r = 0; r < (int)s.size(); r++) {
            if (need[(int)s[r]]-- > 0) missing--;     // s[r] was still needed
            while (missing == 0) {                    // window covers t: try to shrink it
                if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestL = l; }
                if (++need[(int)s[l]] > 0) missing++; // removing s[l] breaks the cover
                l++;
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestL, bestLen);
    }
};
// ---- tests ----
bool covers(const string& w, const string& t) { int c[128] = {0}; for (char x : w) c[(int)x]++; for (char x : t) if (--c[(int)x] < 0) return false; return true; }
int main() {
    bool ok = true;
    vector<tuple<string,string,string>> ex = {{"ADOBECODEBANC","ABC","BANC"},{"a","a","a"},{"a","aa",""}};
    for (auto& [s, t, e] : ex) if (Solution().minWindow(s, t) != e) { ok = false; printf("FAIL 76 example\n"); }
    mt19937 rng(32);
    for (int it = 0; it < 500; it++) {   // answer may not be unique here, so check length + validity
        string s(rng()%12+1, 'a'), t(rng()%4+1, 'a'); for (auto& c : s) c = "aAbc"[rng()%4]; for (auto& c : t) c = "aAbc"[rng()%4];
        int bestLen = INT_MAX;
        for (size_t i = 0; i < s.size(); i++) for (size_t j = i; j < s.size(); j++) if (covers(s.substr(i, j-i+1), t)) bestLen = min(bestLen, (int)(j-i+1));
        string got = Solution().minWindow(s, t);
        bool good = (bestLen == INT_MAX) ? got.empty() : ((int)got.size() == bestLen && covers(got, t) && s.find(got) != string::npos);
        if (!good) { ok = false; printf("FAIL 76 brute\n"); break; }
    }
    if (ok) printf("OK 76\n");
}
