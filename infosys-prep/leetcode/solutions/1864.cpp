// LC 1864 Minimum Number of Swaps to Make the Binary String Alternating
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // swaps needed to turn s into the alternating string that starts with 'start'
    int cost(const string &s, char start) {
        int wrong = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            char want = (i % 2 == 0) ? start : (start == '0' ? '1' : '0');
            if (s[i] != want) wrong++;
        }
        return wrong / 2;   // each swap fixes one misplaced '0' and one misplaced '1'
    }
public:
    int minSwaps(string s) {
        int ones = count(s.begin(), s.end(), '1'), zeros = s.size() - ones;
        if (abs(ones - zeros) > 1) return -1;
        if (ones > zeros) return cost(s, '1');     // must start with the majority char
        if (zeros > ones) return cost(s, '0');
        return min(cost(s, '0'), cost(s, '1'));
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int exp) { int r = Solution().minSwaps(s); if (r != exp) { ok = false; printf("FAIL 1864 %s got %d exp %d\n", s.c_str(), r, exp); } };
    chk("111000", 1); chk("010", 0); chk("1110", -1);
    for (int n = 1; n <= 8; n++) for (int m = 0; m < (1 << n); m++) {   // brute: BFS over swaps
        string s(n, '0'); for (int i = 0; i < n; i++) if (m >> i & 1) s[i] = '1';
        map<string, int> d; d[s] = 0; queue<string> q; q.push(s); int ans = -1;
        while (!q.empty()) { string u = q.front(); q.pop(); bool alt = true; for (int i = 1; i < n; i++) if (u[i] == u[i-1]) alt = false;
            if (alt) { ans = d[u]; break; }
            for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { string v = u; swap(v[i], v[j]); if (!d.count(v)) { d[v] = d[u] + 1; q.push(v); } } }
        chk(s, ans);
    }
    if (ok) puts("OK 1864");
}
