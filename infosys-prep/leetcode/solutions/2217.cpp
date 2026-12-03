// LC 2217 Find Palindrome With Fixed Length
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> kthPalindrome(vector<int>& queries, int intLength) {
        int half = (intLength + 1) / 2;            // the first half decides the palindrome
        long long base = 1;
        for (int i = 1; i < half; i++) base *= 10; // smallest half with no leading zero: 10^(half-1)
        vector<long long> ans;
        for (int q : queries) {
            if (q > 9 * base) { ans.push_back(-1); continue; }   // only 9*10^(half-1) halves exist
            long long left = base + q - 1;         // the q-th half in increasing order
            long long p = left, t = (intLength % 2) ? left / 10 : left;   // skip middle digit if odd
            while (t > 0) { p = p * 10 + t % 10; t /= 10; }           // append mirrored digits
            ans.push_back(p);
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> q{1,2,3,4,5,90}; ok &= Solution().kthPalindrome(q, 3) == vector<long long>{101,111,121,131,141,999}; }
    { vector<int> q{2,4,6}; ok &= Solution().kthPalindrome(q, 4) == vector<long long>{1111,1331,1551}; }
    // brute: list all palindromes of length L (L <= 6) in order
    for (int L = 1; L <= 6 && ok; L++) {
        vector<long long> pal;
        long long lo = 1; for (int i = 1; i < L; i++) lo *= 10;
        for (long long x = (L == 1 ? 1 : lo); x < lo * 10; x++) {
            string s = to_string(x), r = s; reverse(r.begin(), r.end());
            if (s == r) pal.push_back(x);
        }
        vector<int> q; for (int k = 1; k <= (int)pal.size() + 5; k++) q.push_back(k);
        vector<long long> got = Solution().kthPalindrome(q, L);
        for (int k = 0; k < (int)q.size(); k++) {
            long long exp = k < (int)pal.size() ? pal[k] : -1;
            if (got[k] != exp) ok = false;
        }
    }
    { vector<int> q{1000000000, 1}; auto r = Solution().kthPalindrome(q, 15); ok &= r[0] == -1 && r[1] == 100000000000001LL; }
    cout << (ok ? "OK 2217" : "FAIL 2217") << "\n";
}
