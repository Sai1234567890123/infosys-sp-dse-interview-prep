// LC 3043 Find the Length of the Longest Common Prefix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        unordered_set<int> prefixes;           // every numeric prefix of every arr1 value
        for (int x : arr1)
            for (; x > 0; x /= 10) prefixes.insert(x);   // drop the last digit each time
        int best = 0;
        for (int y : arr2) {
            for (; y > 0; y /= 10)
                if (prefixes.count(y)) {       // longest prefix of y shared with some arr1 value
                    best = max(best, (int)to_string(y).size());
                    break;
                }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int best = 0;
    for (int x : a) for (int y : b) {
        string s = to_string(x), t = to_string(y); int k = 0;
        while (k < (int)min(s.size(), t.size()) && s[k] == t[k]) k++;
        best = max(best, k);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,10,100}, b{1000}; ok &= Solution().longestCommonPrefix(a, b) == 3; }
    { vector<int> a{1,2,3}, b{4,4,4}; ok &= Solution().longestCommonPrefix(a, b) == 0; }
    mt19937 rng(137);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6; vector<int> a(n), b(m);
        for (auto& x : a) x = 1 + rng() % (rng() % 2 ? 300 : 100000000);
        for (auto& x : b) x = 1 + rng() % (rng() % 2 ? 300 : 100000000);
        if (Solution().longestCommonPrefix(a, b) != brute(a, b)) { ok = false; cout << "FAIL 3043 case\n"; }
    }
    cout << (ok ? "OK 3043" : "FAIL 3043") << "\n";
}
