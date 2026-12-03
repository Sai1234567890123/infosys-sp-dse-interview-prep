// LC 927 Three Equal Parts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> threeEqualParts(vector<int>& arr) {
        int n = arr.size();
        int ones = count(arr.begin(), arr.end(), 1);
        if (ones == 0) return {0, n - 1};            // every part is value 0
        if (ones % 3) return {-1, -1};
        int k = ones / 3;
        // p1, p2, p3 = index of the first 1 of each part
        int p1 = -1, p2 = -1, p3 = -1, seen = 0;
        for (int i = 0; i < n; i++)
            if (arr[i] == 1) {
                if (seen == 0) p1 = i;
                else if (seen == k) p2 = i;
                else if (seen == 2 * k) p3 = i;
                seen++;
            }
        int len = n - p3;                            // the last part fixes the pattern (incl. trailing zeros)
        if (p1 + len > p2 || p2 + len > p3) return {-1, -1};
        for (int t = 0; t < len; t++)
            if (arr[p1 + t] != arr[p3 + t] || arr[p2 + t] != arr[p3 + t]) return {-1, -1};
        return {p1 + len - 1, p2 + len};
    }
};
// ---- tests ----
string val(const vector<int>& a, int l, int r) {   // binary value of a[l..r] without leading zeros
    string s; for (int i = l; i <= r; i++) s += char('0' + a[i]);
    size_t p = s.find('1'); return p == string::npos ? "0" : s.substr(p);
}
bool valid(const vector<int>& a, vector<int> res) {
    int n = a.size(), i = res[0], j = res[1];
    if (!(0 <= i && i + 1 < j && j <= n - 1)) return false;
    return val(a, 0, i) == val(a, i + 1, j - 1) && val(a, i + 1, j - 1) == val(a, j, n - 1);
}
bool possible(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i + 2; j < n; j++) if (valid(a, {i, j})) return true;
    return false;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, vector<int>>> tests = {{{1,0,1,0,1}, {0,3}}, {{1,1,0,1,1}, {-1,-1}}, {{1,1,0,0,1}, {0,2}}};
    for (auto& [a, exp] : tests) {
        auto got = Solution().threeEqualParts(a);
        if (got != exp) { ok = false; cout << "FAIL 927 got " << got[0] << "," << got[1] << "\n"; }
    }
    mt19937 rng(927);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 3; vector<int> a(n); for (auto& x : a) x = rng() % 2;
        auto got = Solution().threeEqualParts(a);
        bool can = possible(a);
        if (can ? !valid(a, got) : (got != vector<int>{-1, -1})) { ok = false; cout << "FAIL 927 random\n"; }
    }
    if (ok) cout << "OK 927\n";
}
