// LC 2904 Shortest and Lexicographically Smallest Beautiful String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string shortestBeautifulSubstring(string s, int k) {
        vector<int> ones;                              // positions of '1'
        for (int i = 0; i < (int)s.size(); i++) if (s[i] == '1') ones.push_back(i);
        string best;
        // A shortest beautiful substring starts and ends with '1',
        // so it spans k consecutive ones: ones[i] .. ones[i+k-1].
        for (int i = 0; i + k <= (int)ones.size(); i++) {
            string cand = s.substr(ones[i], ones[i + k - 1] - ones[i] + 1);
            if (best.empty() || cand.size() < best.size() || (cand.size() == best.size() && cand < best))
                best = cand;
        }
        return best;                                   // "" if fewer than k ones
    }
};
// ---- tests ----
string brute(const string& s, int k) {
    string best; int n = s.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        string t = s.substr(i, j - i + 1);
        if (count(t.begin(), t.end(), '1') != k) continue;
        if (best.empty() || t.size() < best.size() || (t.size() == best.size() && t < best)) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    ok &= Solution().shortestBeautifulSubstring("100011001", 3) == "11001";
    ok &= Solution().shortestBeautifulSubstring("1011", 2) == "11";
    ok &= Solution().shortestBeautifulSubstring("000", 1) == "";
    mt19937 rng(53);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 14; string s; for (int i = 0; i < n; i++) s += "01"[rng() % 2];
        int k = 1 + rng() % n;
        if (Solution().shortestBeautifulSubstring(s, k) != brute(s, k)) ok = false;
    }
    cout << (ok ? "OK 2904" : "FAIL 2904") << "\n";
}
