// LC 433 Minimum Genetic Mutation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        if (startGene == endGene) return 0;
        unordered_set<string> valid(bank.begin(), bank.end());
        if (!valid.count(endGene)) return -1;       // target must be in the bank
        queue<string> q; q.push(startGene);
        unordered_set<string> seen{startGene};
        const string letters = "ACGT";
        for (int steps = 0; !q.empty(); steps++) {  // BFS level = number of mutations
            for (int sz = q.size(); sz > 0; sz--) {
                string g = q.front(); q.pop();
                if (g == endGene) return steps;
                for (int i = 0; i < (int)g.size(); i++) {
                    char orig = g[i];
                    for (char ch : letters) {       // try every single-character change
                        if (ch == orig) continue;
                        g[i] = ch;
                        if (valid.count(g) && !seen.count(g)) { seen.insert(g); q.push(g); }
                    }
                    g[i] = orig;
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(string s, string e, vector<string> bank) {    // Bellman-Ford style relaxation
    vector<string> nodes = bank; nodes.push_back(s);
    int k = nodes.size(); vector<int> d(k, 1e9); d[k-1] = 0;
    auto adj = [](const string& a, const string& b) { int c = 0; for (int i = 0; i < 8; i++) c += a[i] != b[i]; return c == 1; };
    for (int r = 0; r < k; r++) for (int i = 0; i < k; i++) for (int j = 0; j < k - 1; j++)
        if (adj(nodes[i], nodes[j])) d[j] = min(d[j], d[i] + 1);
    if (s == e) return 0;
    int best = 1e9;
    for (int j = 0; j < k - 1; j++) if (nodes[j] == e) best = min(best, d[j]);
    return best >= 1e9 ? -1 : best;
}
int main() {
    bool ok = true;
    { vector<string> b{"AACCGGTA"}; ok &= Solution().minMutation("AACCGGTT", "AACCGGTA", b) == 1; }
    { vector<string> b{"AACCGGTA","AACCGCTA","AAACGGTA"}; ok &= Solution().minMutation("AACCGGTT", "AAACGGTA", b) == 2; }
    if (!ok) { cout << "FAIL 433 examples\n"; return 0; }
    mt19937 rng(5);
    auto mutate = [&](string g) { g[rng() % 8] = "ACGT"[rng() % 4]; return g; };
    for (int it = 0; it < 400; it++) {
        string s = "AAAAAAAA"; for (auto& c : s) c = "ACGT"[rng() % 2];
        vector<string> bank; string cur = s;
        int k = rng() % 11;
        for (int i = 0; i < k; i++) { cur = (rng() % 3 == 0) ? mutate(s) : mutate(cur); bank.push_back(cur); }
        string e = (k > 0 && rng() % 4) ? bank[rng() % k] : mutate(s);
        if (Solution().minMutation(s, e, bank) != brute(s, e, bank)) { cout << "FAIL 433 brute\n"; return 0; }
    }
    cout << "OK 433\n";
}
