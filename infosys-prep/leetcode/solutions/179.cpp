// LC 179 Largest Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestNumber(vector<int>& nums) {
        vector<string> s;
        for (int x : nums) s.push_back(to_string(x));
        // a goes before b if the concatenation a+b is bigger than b+a
        sort(s.begin(), s.end(), [](const string &a, const string &b) { return a + b > b + a; });
        if (s[0] == "0") return "0";                    // all zeros -> "0", not "000"
        string res;
        for (auto &x : s) res += x;
        return res;
    }
};
// ---- tests ----
string brute(vector<int> a) {
    sort(a.begin(), a.end()); string best;
    do { string t; for (int x : a) t += to_string(x); if (t > best) best = t; } while (next_permutation(a.begin(), a.end()));
    size_t p = best.find_first_not_of('0'); return p == string::npos ? "0" : best.substr(p);
}
int main() {
    bool ok = true;
    { vector<int> a{10,2}; ok &= Solution().largestNumber(a) == "210"; }
    { vector<int> a{3,30,34,5,9}; ok &= Solution().largestNumber(a) == "9534330"; }
    mt19937 rng(179);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> a(n); for (auto &x : a) x = (rng() % 4 == 0) ? 0 : rng() % 400;
        vector<int> b = a;
        if (Solution().largestNumber(a) != brute(b)) ok = false;
    }
    cout << (ok ? "OK 179" : "FAIL 179") << endl;
}
