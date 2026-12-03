// LC 2468 Split Message Based on Limit
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static int digits(int x) { return to_string(x).size(); }
public:
    vector<string> splitMessage(string message, int limit) {
        int n = message.size();
        long long sumDigA = 0;                      // total digits of a = 1..b
        for (int b = 1; b <= n; b++) {
            int db = digits(b);
            sumDigA += db;
            if (3 + 2 * db >= limit) break;          // even part b has no room for text; larger b is only worse
            // text capacity of b parts: each part loses 3 ("<", "/", ">") + digits(b) + digits(a)
            long long cap = (long long)b * (limit - 3 - db) - sumDigA;
            if (cap < n) continue;                   // capacity is not monotone in b, so keep scanning
            vector<string> res;                      // first b that fits = fewest parts; fill greedily
            int pos = 0;
            for (int a = 1; a <= b; a++) {
                int take = min(limit - 3 - db - digits(a), n - pos);
                res.push_back(message.substr(pos, take) + "<" + to_string(a) + "/" + to_string(b) + ">");
                pos += take;
            }
            return res;
        }
        return {};
    }
};
// ---- tests ----
// brute: try every b, fill each non-last part exactly to limit, last part gets the rest
static vector<string> brute(const string& m, int limit) {
    int n = m.size();
    for (int b = 1; b <= 2 * n + 20; b++) {
        string sb = to_string(b);
        vector<string> res; int pos = 0; bool ok = true;
        for (int a = 1; a <= b && ok; a++) {
            string suf = "<" + to_string(a) + "/" + sb + ">";
            int cap = limit - (int)suf.size();
            if (cap < 0) { ok = false; break; }
            if (a < b) {
                if (pos + cap > n) { ok = false; break; }
                res.push_back(m.substr(pos, cap) + suf); pos += cap;
            } else {
                int rest = n - pos;
                if (rest > cap) { ok = false; break; }
                res.push_back(m.substr(pos, rest) + suf); pos += rest;
            }
        }
        if (ok && pos == n) return res;
    }
    return {};
}
int main() {
    bool ok = true;
    auto check = [&](string msg, int limit, vector<string> exp, const char* name) {
        Solution s;
        auto got = s.splitMessage(msg, limit);
        if (got != exp) { ok = false; printf("FAIL 2468 %s\n", name); }
    };
    check("this is really a very awesome message", 9,
          {"thi<1/14>","s i<2/14>","s r<3/14>","eal<4/14>","ly <5/14>","a v<6/14>","ery<7/14>",
           " aw<8/14>","eso<9/14>","me<10/14>"," m<11/14>","es<12/14>","sa<13/14>","ge<14/14>"}, "ex1");
    check("short message", 15, {"short mess<1/2>", "age<2/2>"}, "ex2");
    mt19937 rng(52);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 120 + 1, limit = rng() % 14 + 1;
        string m(n, 'a');
        for (auto& c : m) c = (rng() % 5 == 0) ? ' ' : char('a' + rng() % 26);
        Solution s;
        if (s.splitMessage(m, limit) != brute(m, limit)) { ok = false; printf("FAIL 2468 brute n=%d limit=%d\n", n, limit); }
    }
    if (ok) printf("OK 2468\n");
}
