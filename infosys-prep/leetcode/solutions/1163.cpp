// LC 1163 Last Substring in Lexicographical Order
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string lastSubstring(string s) {
        // The answer is the largest suffix. i = best start so far, j = challenger, k = matched length.
        int n = s.size(), i = 0, j = 1, k = 0;
        while (j + k < n) {
            if (s[i + k] == s[j + k]) {
                k++;                                  // still tied, compare further
            } else if (s[i + k] < s[j + k]) {
                // suffix j beats i; starts i..i+k also lose to the matching starts in j's run
                i = max(i + k + 1, j);
                j = i + 1;
                k = 0;
            } else {
                j = j + k + 1;                        // starts j..j+k lose to i..i+k, skip them
                k = 0;
            }
        }
        return s.substr(i);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, string want, const char* tag) {
        string r = Solution().lastSubstring(s);
        if (r != want) { ok = false; cout << "FAIL 1163 " << tag << " " << s << " got " << r << " want " << want << "\n"; }
    };
    chk("abab", "bab", "ex1");
    chk("leetcode", "tcode", "ex2");
    chk("zzzz", "zzzz", "same");
    mt19937 rng(83);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 15, a = 1 + rng() % 3;
        string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % a;
        string best = "";
        for (int i = 0; i < n; i++) best = max(best, s.substr(i));
        chk(s, best, "brute");
    }
    string big(400000, 'a'); big.back() = 'b';
    string big2(400000, 'z');
    auto t0 = clock();
    chk(big, "b", "big"); chk(big2, big2, "big2");
    if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1) { ok = false; cout << "FAIL 1163 slow\n"; }
    cout << (ok ? "OK 1163" : "FAIL 1163") << "\n";
}
