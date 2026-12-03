// LC 556 Next Greater Element III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int nextGreaterElement(int n) {
        string d = to_string(n);
        int i = (int)d.size() - 2;
        while (i >= 0 && d[i] >= d[i + 1]) i--;         // rightmost digit smaller than its right neighbour
        if (i < 0) return -1;                            // digits are non-increasing: already the largest
        int j = (int)d.size() - 1;
        while (d[j] <= d[i]) j--;                        // smallest digit to the right that is bigger than d[i]
        swap(d[i], d[j]);
        reverse(d.begin() + i + 1, d.end());             // make the suffix as small as possible
        long long v = stoll(d);
        return v > INT_MAX ? -1 : (int)v;                // answer must fit in 32 bits
    }
};
// ---- tests ----
int brute(int n) {
    string d = to_string(n); sort(d.begin(), d.end());
    for (long long v = n + 1; v < 1000000; v++) { string e = to_string(v); sort(e.begin(), e.end()); if (e == d) return (int)v; }
    return -1;
}
int main() {
    bool ok = true;
    if (Solution().nextGreaterElement(12) != 21) { ok = false; cout << "FAIL 556 ex1\n"; }
    if (Solution().nextGreaterElement(21) != -1) { ok = false; cout << "FAIL 556 ex2\n"; }
    if (Solution().nextGreaterElement(2147483476) != 2147483647) { ok = false; cout << "FAIL 556 edge1\n"; }
    if (Solution().nextGreaterElement(2147483486) != -1) { ok = false; cout << "FAIL 556 edge2\n"; }
    mt19937 rng(21);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 99999 + 1;
        if (Solution().nextGreaterElement(n) != brute(n)) { ok = false; cout << "FAIL 556 brute " << n << "\n"; }
    }
    if (ok) cout << "OK 556\n";
}
