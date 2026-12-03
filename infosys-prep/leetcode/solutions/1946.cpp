// LC 1946 Largest Number After Mutating Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string maximumNumber(string num, vector<int>& change) {
        int n = num.size(), i = 0;
        // start at the first digit that strictly improves (earliest position matters most)
        while (i < n && change[num[i] - '0'] <= num[i] - '0') i++;
        // keep mutating while the digit does not get worse
        while (i < n && change[num[i] - '0'] >= num[i] - '0') {
            num[i] = '0' + change[num[i] - '0'];
            i++;
        }
        return num;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<int> c, string exp) { string r = Solution().maximumNumber(s, c); if (r != exp) { ok = false; printf("FAIL 1946 got %s exp %s\n", r.c_str(), exp.c_str()); } };
    chk("132", {9,8,5,0,3,6,4,2,6,8}, "832"); chk("021", {9,4,3,5,7,2,1,9,0,6}, "934"); chk("5", {1,4,7,5,3,2,5,6,9,4}, "5");
    mt19937 rng(17);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 7 + 1; string s; for (int i = 0; i < n; i++) s += char('0' + rng() % 10);
        vector<int> c(10); for (auto& x : c) x = rng() % 10;
        string b = s;   // brute: every substring
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) { string u = s; for (int k = i; k <= j; k++) u[k] = '0' + c[u[k] - '0']; b = max(b, u); }
        chk(s, c, b);
    }
    if (ok) puts("OK 1946");
}
