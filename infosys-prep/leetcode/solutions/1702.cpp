// LC 1702 Maximum Binary String After Change
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string maximumBinaryString(string binary) {
        int n = binary.size();
        int first = binary.find('0');
        if (first == (int)string::npos) return binary;       // already all ones
        int zeros = count(binary.begin() + first, binary.end(), '0');
        // "10"->"01" pulls every zero left until they sit together starting at 'first';
        // then "00"->"10" turns all but the last of them into ones.
        string res(n, '1');
        res[first + zeros - 1] = '0';
        return res;
    }
};
// ---- tests ----
string brute(string s) {
    set<string> seen{s}; queue<string> q; q.push(s); string best = s;
    while (!q.empty()) {
        string c = q.front(); q.pop(); best = max(best, c);
        for (size_t i = 0; i + 1 < c.size(); i++) {
            string d = c;
            if (c[i] == '0' && c[i + 1] == '0') d[i] = '1';
            else if (c[i] == '1' && c[i + 1] == '0') { d[i] = '0'; d[i + 1] = '1'; }
            else continue;
            if (seen.insert(d).second) q.push(d);
        }
    }
    return best;
}
int main() {
    bool ok = true; Solution s;
    if (s.maximumBinaryString("000110") != "111011") ok = false;
    if (s.maximumBinaryString("01") != "01") ok = false;
    mt19937 rng(5);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1; string b(n, '0'); for (auto &c : b) c = '0' + rng() % 2;
        if (s.maximumBinaryString(b) != brute(b)) { ok = false; cout << b << endl; }
    }
    puts(ok ? "OK 1702" : "FAIL 1702");
}
