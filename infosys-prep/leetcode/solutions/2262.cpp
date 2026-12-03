// LC 2262 Total Appeal of A String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long appealSum(string s) {
        long long n = s.size(), total = 0;
        vector<long long> last(26, -1);          // last index where each letter appeared
        for (long long i = 0; i < n; i++) {
            int c = s[i] - 'a';
            // s[i] is the first occurrence of its letter in substrings [l..r] with last[c] < l <= i <= r
            total += (i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};
// ---- tests ----
long long brute(const string& s) {
    long long t = 0; int n = s.size();
    for (int l = 0; l < n; l++) { set<char> st; for (int r = l; r < n; r++) { st.insert(s[r]); t += st.size(); } }
    return t;
}
int main() {
    bool ok = true;
    ok &= Solution().appealSum("abbca") == 28;
    ok &= Solution().appealSum("code") == 20;
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 20; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 4);
        if (Solution().appealSum(s) != brute(s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2262" : "FAIL 2262") << "\n";
}
