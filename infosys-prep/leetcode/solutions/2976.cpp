// LC 2976 Minimum Cost to Convert String I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) {
        const long long INF = LLONG_MAX / 4;
        vector<vector<long long>> d(26, vector<long long>(26, INF));
        for (int i = 0; i < 26; i++) d[i][i] = 0;
        for (size_t i = 0; i < cost.size(); i++) {   // keep the cheapest direct edge
            int u = original[i] - 'a', v = changed[i] - 'a';
            d[u][v] = min(d[u][v], (long long)cost[i]);
        }
        // Floyd-Warshall on the 26 letters: cheapest chain of changes
        for (int k = 0; k < 26; k++)
            for (int i = 0; i < 26; i++)
                for (int j = 0; j < 26; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        long long total = 0;
        for (size_t i = 0; i < source.size(); i++) {
            long long c = d[source[i] - 'a'][target[i] - 'a'];
            if (c >= INF) return -1;
            total += c;
        }
        return total;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<char> o{'a','b','c','c','e','d'}, c{'b','c','b','e','b','e'}; vector<int> w{2,5,5,1,2,20};
      if (Solution().minimumCost("abcd", "acbe", o, c, w) != 28) { ok = false; cout << "FAIL 2976 ex1\n"; } }
    { vector<char> o{'a','c'}, c{'c','b'}; vector<int> w{1,2};
      if (Solution().minimumCost("aaaa", "bbbb", o, c, w) != 12) { ok = false; cout << "FAIL 2976 ex2\n"; } }
    { vector<char> o{'a'}, c{'e'}; vector<int> w{10000};
      if (Solution().minimumCost("abcd", "abce", o, c, w) != -1) { ok = false; cout << "FAIL 2976 ex3\n"; } }
    if (ok) cout << "OK 2976\n";
}
