// LC 1363 Largest Multiple of Three
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestMultipleOfThree(vector<int>& digits) {
        int cnt[10] = {0}, sum = 0;
        for (int d : digits) { cnt[d]++; sum += d; }
        // remove the smallest digit whose value % 3 == r; returns false if none exists
        auto removeOne = [&](int r) {
            for (int d = r; d <= 9; d += 3) if (cnt[d]) { cnt[d]--; return true; }
            return false;
        };
        if (sum % 3 == 1) {
            if (!removeOne(1)) { removeOne(2); removeOne(2); }   // else drop two digits that are 2 mod 3
        } else if (sum % 3 == 2) {
            if (!removeOne(2)) { removeOne(1); removeOne(1); }   // else drop two digits that are 1 mod 3
        }
        string res;
        for (int d = 9; d >= 0; d--) res += string(cnt[d], char('0' + d));   // biggest digits first
        if (!res.empty() && res[0] == '0') return "0";                       // only zeros left
        return res;
    }
};
// ---- tests ----
bool bigger(const string& a, const string& b) {     // numeric compare of normalised strings ("" = no answer)
    if (a.size() != b.size()) return a.size() > b.size();
    return a > b;
}
string brute(const vector<int>& d) {
    int n = d.size(); string best = "";
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> pick; int s = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) { pick.push_back(d[i]); s += d[i]; }
        if (s % 3) continue;
        sort(pick.rbegin(), pick.rend());
        string t; for (int x : pick) t += char('0' + x);
        if (t[0] == '0') t = "0";
        if (bigger(t, best)) best = t;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> d{8,1,9}; ok &= Solution().largestMultipleOfThree(d) == "981"; }
    { vector<int> d{8,6,7,1,0}; ok &= Solution().largestMultipleOfThree(d) == "8760"; }
    { vector<int> d{1}; ok &= Solution().largestMultipleOfThree(d) == ""; }
    if (!ok) cout << "FAIL 1363 example\n";
    mt19937 rng(67);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> d(n); for (auto &x : d) x = rng() % 10;
        if (rng() % 4 == 0) for (auto &x : d) x = rng() % 3;      // more zeros / small digits
        if (Solution().largestMultipleOfThree(d) != brute(d)) { ok = false; cout << "FAIL 1363 brute\n"; }
    }
    if (ok) cout << "OK 1363\n";
}
