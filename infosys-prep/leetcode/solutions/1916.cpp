// LC 1916 Count Ways to Build Rooms in an Ant Colony
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    long long power(long long b, long long e) { long long r = 1; b %= MOD; for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
public:
    int waysToBuildRooms(vector<int>& prevRoom) {
        int n = prevRoom.size();
        vector<vector<int>> children(n);
        for (int i = 1; i < n; i++) children[prevRoom[i]].push_back(i);
        // BFS order from room 0; walking it backwards gives children before parents (no deep recursion)
        vector<int> order = {0};
        for (size_t h = 0; h < order.size(); h++)
            for (int c : children[order[h]]) order.push_back(c);
        vector<long long> sz(n, 1);
        for (int h = n - 1; h > 0; h--) sz[prevRoom[order[h]]] += sz[order[h]];
        // valid build orders = topological orders of a rooted tree = n! / prod(subtree sizes):
        // in a random order, each room must come first within its own subtree (prob 1/size)
        long long num = 1, den = 1;
        for (int i = 1; i <= n; i++) num = num * i % MOD;
        for (int i = 0; i < n; i++) den = den * sz[i] % MOD;
        return num * power(den, MOD - 2) % MOD;      // divide via Fermat inverse
    }
};
// ---- tests ----
int brute(vector<int>& p) {
    int n = p.size(); vector<int> perm(n - 1); iota(perm.begin(), perm.end(), 1); int c = 0;
    do { vector<bool> built(n, false); built[0] = true; bool g = true;
         for (int x : perm) { if (!built[p[x]]) { g = false; break; } built[x] = true; }
         c += g; } while (next_permutation(perm.begin(), perm.end()));
    return c;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{-1,0,1},{-1,0,0,1,2}}; vector<int> out = {1,6};
    for (int i = 0; i < 2; i++) if (Solution().waysToBuildRooms(in[i]) != out[i]) { ok = false; cout << "FAIL 1916 ex" << i + 1 << "\n"; }
    mt19937 rng(1916);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 8 + 2; vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin() + 1, lab.end(), rng);
        vector<int> p(n, -1); for (int v = 1; v < n; v++) p[lab[v]] = lab[rng() % v];   // random tree rooted at 0
        if (Solution().waysToBuildRooms(p) != brute(p)) { ok = false; cout << "FAIL 1916 brute\n"; }
    }
    vector<int> chain(100000); chain[0] = -1; for (int i = 1; i < 100000; i++) chain[i] = i - 1;   // deep tree
    if (Solution().waysToBuildRooms(chain) != 1) { ok = false; cout << "FAIL 1916 chain\n"; }
    if (ok) cout << "OK 1916\n";
}
