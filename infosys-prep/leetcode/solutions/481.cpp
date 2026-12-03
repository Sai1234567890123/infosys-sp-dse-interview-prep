// LC 481 Magical String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int magicalString(int n) {
        vector<int> s = {1, 2, 2};
        int head = 2;                        // s[head] tells the length of the next group to append
        while ((int)s.size() < n) {
            int next = 3 - s.back();         // groups alternate between 1 and 2
            for (int k = 0; k < s[head]; k++) s.push_back(next);
            head++;
        }
        return count(s.begin(), s.begin() + n, 1);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, int exp) {
        int got = Solution().magicalString(n);
        if (got != exp) { ok = false; cout << "FAIL 481 n=" << n << " got " << got << " exp " << exp << "\n"; }
    };
    chk(6, 3); chk(1, 1);
    // Check against the prefix given in the statement for every n it covers.
    string pre = "1221121221221121122";
    for (int n = 1; n <= (int)pre.size(); n++) chk(n, count(pre.begin(), pre.begin() + n, '1'));
    // Brute check: build a long string independently and verify it describes itself (run lengths == the string).
    string t = "122";
    for (size_t h = 2; t.size() < 3000; h++) t += string(t[h] - '0', t.back() == '1' ? '2' : '1');
    vector<int> runs;
    for (size_t i = 0; i < t.size(); ) { size_t j = i; while (j < t.size() && t[j] == t[i]) j++; runs.push_back(j - i); i = j; }
    for (size_t k = 0; k + 1 < runs.size(); k++) if (runs[k] != t[k] - '0') ok = false;
    for (int n = 1; n <= 2000; n++) chk(n, count(t.begin(), t.begin() + n, '1'));
    cout << (ok ? "OK 481" : "FAIL 481") << "\n";
}
