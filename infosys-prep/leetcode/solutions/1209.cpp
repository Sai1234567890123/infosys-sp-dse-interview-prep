// LC 1209 Remove All Adjacent Duplicates in String II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string removeDuplicates(string s, int k) {
        vector<pair<char,int>> st;              // (letter, length of its current run)
        for (char c : s) {
            if (!st.empty() && st.back().first == c) {
                if (++st.back().second == k) st.pop_back();   // run reached k: delete it
            } else {
                st.push_back({c, 1});
            }
        }
        string res;
        for (auto& [c, cnt] : st) res.append(cnt, c);
        return res;
    }
};
// ---- tests ----
string brute(string s, int k) {   // repeatedly delete any run of k equal letters
    while (true) {
        bool ch = false;
        for (int i = 0; i + k <= (int)s.size(); i++) {
            bool same = true; for (int j = 1; j < k; j++) if (s[i + j] != s[i]) { same = false; break; }
            if (same) { s.erase(i, k); ch = true; break; }
        }
        if (!ch) return s;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().removeDuplicates("abcd", 2) == "abcd";
    ok &= Solution().removeDuplicates("deeedbbcccbdaa", 3) == "aa";
    ok &= Solution().removeDuplicates("pbbcggttciiippooaais", 2) == "ps";
    if (!ok) { cout << "FAIL 1209 examples\n"; return 0; }
    mt19937 rng(43);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15, k = 2 + rng() % 3, c = 1 + rng() % 3; string s(n, 'a');
        for (auto &ch : s) ch = 'a' + rng() % c;
        if (Solution().removeDuplicates(s, k) != brute(s, k)) { cout << "FAIL 1209 brute\n"; return 0; }
    }
    cout << "OK 1209\n";
}
