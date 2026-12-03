// LC 854 K-Similar Strings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kSimilarity(string s1, string s2) {
        int n = s1.size();
        queue<pair<string,int>> q;                    // (current string, first index that may still mismatch)
        unordered_set<string> seen = {s1};
        q.push({s1, 0});
        for (int steps = 0; ; steps++) {              // BFS: level = number of swaps
            for (int sz = q.size(); sz > 0; sz--) {
                auto [s, i] = q.front(); q.pop();
                while (i < n && s[i] == s2[i]) i++;   // skip the already-correct prefix
                if (i == n) return steps;
                // only swaps that put the right letter at position i, from a position that is itself wrong
                for (int j = i + 1; j < n; j++)
                    if (s[j] == s2[i] && s[j] != s2[j]) {
                        swap(s[i], s[j]);
                        if (seen.insert(s).second) q.push({s, i + 1});
                        swap(s[i], s[j]);
                    }
            }
        }
    }
};
// ---- tests ----
int brute(string a, string b) {
    map<string, int> d; queue<string> q; d[a] = 0; q.push(a);
    while (!q.empty()) {
        string s = q.front(); q.pop();
        if (s == b) return d[s];
        for (size_t i = 0; i < s.size(); i++) for (size_t j = i + 1; j < s.size(); j++) {
            string t = s; swap(t[i], t[j]);
            if (!d.count(t)) { d[t] = d[s] + 1; q.push(t); }
        }
    }
    return -1;
}
int main() {
    bool good = true;
    auto check = [&](string a, string b, int exp) {
        int got = Solution().kSimilarity(a, b);
        if (got != exp) { good = false; printf("FAIL 854 %s %s got %d exp %d\n", a.c_str(), b.c_str(), got, exp); }
    };
    check("ab", "ba", 1);
    check("abc", "bca", 2);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 7; string a(n, 'a');
        for (auto& c : a) c = 'a' + rng() % 4;
        string b = a; shuffle(b.begin(), b.end(), rng);
        check(a, b, brute(a, b));
    }
    {   // a hard length-20 case runs fast
        auto t0 = clock(); Solution().kSimilarity("abcdefabcdefabcdefab", "fedcbafedcbafedcbaba");
        if (double(clock() - t0) / CLOCKS_PER_SEC > 2.0) { good = false; puts("FAIL 854 slow"); }
    }
    if (good) puts("OK 854");
}
