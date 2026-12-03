// Exam playbook templates. Each block between "// == name ==" and "// == end ==" is shown in the guide.
// main() at the bottom tests every block (run: g++ -std=c++17 -O2 -Wall templates.cpp && ./a.out).
#include <bits/stdc++.h>
using namespace std;

#if 0   // shown in the guide only (it has its own main)
// == skeleton ==
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1'000'000'007LL;
const ll INF = (ll)4e18;

void solve() {
    int n; cin >> n;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    // ... work with ll everywhere, print one answer ...
    cout << 0 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;           // only if the input starts with a test count
    while (t--) solve();
}
// == end ==
#endif
using ll = long long;
const ll MOD = 1'000'000'007LL;

// == binary_search_answer ==
// Smallest x in [lo, hi] with ok(x) true. ok must be monotonic: false...false true...true.
template <class F> ll firstTrue(ll lo, ll hi, F ok) {
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid + 1;
    }
    return lo;                       // if hi itself fails, the answer is "none": check ok(lo) after
}
// Example: minimum ship capacity to carry weights w in d days (LC 1011).
int shipWithinDays(vector<int>& w, int d) {
    ll lo = *max_element(w.begin(), w.end()), hi = accumulate(w.begin(), w.end(), 0LL);
    return (int)firstTrue(lo, hi, [&](ll cap) {
        ll days = 1, cur = 0;
        for (int x : w) { if (cur + x > cap) { days++; cur = 0; } cur += x; }
        return days <= d;
    });
}
// == end ==

// == prefix_2d ==
// P[i+1][j+1] = sum of a[0..i][0..j]; rectangle (r1,c1)-(r2,c2) inclusive in O(1).
struct Prefix2D {
    vector<vector<ll>> P;
    Prefix2D(const vector<vector<ll>>& a) {
        int n = a.size(), m = n ? a[0].size() : 0;
        P.assign(n + 1, vector<ll>(m + 1, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                P[i+1][j+1] = a[i][j] + P[i][j+1] + P[i+1][j] - P[i][j];
    }
    ll sum(int r1, int c1, int r2, int c2) const {
        return P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1];
    }
};
// == end ==

// == difference_array ==
// Add v to every a[l..r] for many updates, then read all values once: O(n + q).
vector<ll> applyRangeAdds(int n, const vector<array<ll,3>>& upd) {   // {l, r, v}
    vector<ll> d(n + 1, 0);
    for (auto [l, r, v] : upd) { d[l] += v; d[r + 1] -= v; }
    vector<ll> a(n);
    ll run = 0;
    for (int i = 0; i < n; i++) { run += d[i]; a[i] = run; }
    return a;
}
// == end ==

// == sliding_window ==
// Longest window where a condition holds and shrinking keeps it valid (here: at most k distinct values).
int longestAtMostKDistinct(const vector<int>& a, int k) {
    unordered_map<int,int> cnt; cnt.reserve(a.size() * 2);
    int best = 0;
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        cnt[a[r]]++;
        while ((int)cnt.size() > k) { if (--cnt[a[l]] == 0) cnt.erase(a[l]); l++; }
        best = max(best, r - l + 1);
    }
    return best;
}
// "Exactly k" = atMost(k) - atMost(k-1) when you need to COUNT windows.
// == end ==

// == subarray_sum_hash ==
// Count subarrays with sum exactly k (works with negatives): prefix sums + hash map of seen prefixes.
ll countSubarraysSumK(const vector<ll>& a, ll k) {
    unordered_map<ll,ll> seen; seen.reserve(a.size() * 2);
    seen[0] = 1;
    ll pre = 0, ans = 0;
    for (ll x : a) { pre += x; auto it = seen.find(pre - k); if (it != seen.end()) ans += it->second; seen[pre]++; }
    return ans;
}
// == end ==

// == kadane ==
// Maximum subarray sum (non-empty). For "max product" keep both max and min ending here.
ll maxSubarray(const vector<ll>& a) {
    ll best = a[0], cur = a[0];
    for (size_t i = 1; i < a.size(); i++) { cur = max(a[i], cur + a[i]); best = max(best, cur); }
    return best;
}
// == end ==

// == monotonic_stack ==
// prevLess[i] = index of previous element < a[i] (or -1); nextLessEq[i] = next element <= a[i] (or n).
// Sum of min over all subarrays = sum a[i] * (i - prevLess[i]) * (nextLessEq[i] - i).
ll sumSubarrayMins(const vector<ll>& a) {
    int n = a.size();
    vector<int> pl(n), nl(n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        pl[i] = st.empty() ? -1 : st.back(); st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && a[st.back()] > a[i]) st.pop_back();
        nl[i] = st.empty() ? n : st.back(); st.push_back(i);
    }
    ll s = 0;
    for (int i = 0; i < n; i++) s += a[i] * (i - pl[i]) * (ll)(nl[i] - i);
    return s;
}
// == end ==

// == monotonic_deque ==
// Max of every window of size k in O(n). Same deque powers "dp[i] = v[i] + max(dp[i-k..i-1])".
vector<ll> windowMax(const vector<ll>& a, int k) {
    deque<int> dq; vector<ll> out;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) out.push_back(a[dq.front()]);
    }
    return out;
}
// == end ==

// == dsu ==
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};
// == end ==

// == kruskal ==
// Minimum spanning tree weight; edges {w, u, v}. Returns -1 if the graph is not connected.
ll kruskal(int n, vector<array<ll,3>> edges) {
    sort(edges.begin(), edges.end());
    DSU d(n); ll total = 0; int used = 0;
    for (auto [w, u, v] : edges) if (d.unite(u, v)) { total += w; used++; }
    return used == n - 1 ? total : -1;
}
// "Build it yourself at cost c" (a well, a generator): add a virtual node n with edge cost c to every node.
// == end ==

// == bfs_grid ==
// Shortest steps from (sr,sc) to every cell, '#' = wall. Multi-source: push all sources first with dist 0.
vector<vector<int>> bfsGrid(const vector<string>& g, int sr, int sc) {
    int n = g.size(), m = g[0].size();
    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int,int>> q; q.push({sr, sc}); dist[sr][sc] = 0;
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= n || nc >= m || g[nr][nc] == '#' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1; q.push({nr, nc});
        }
    }
    return dist;
}
// == end ==

// == dijkstra ==
// adj[u] = {v, w}, w >= 0. Returns distances (INF if unreachable).
vector<ll> dijkstra(int n, const vector<vector<pair<int,ll>>>& adj, int src) {
    const ll INFD = LLONG_MAX / 4;
    vector<ll> d(n, INFD);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    d[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != d[u]) continue;                 // stale entry
        for (auto [v, w] : adj[u]) if (du + w < d[v]) { d[v] = du + w; pq.push({d[v], v}); }
    }
    return d;
}
// 0/1 weights: use a deque (push_front for 0, push_back for 1) instead.
// == end ==

// == topo_sort ==
// Kahn's algorithm. Returns an order, or an empty vector if there is a cycle.
vector<int> topoSort(int n, const vector<vector<int>>& adj) {
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < n; u++) if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop(); order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return (int)order.size() == n ? order : vector<int>{};
}
// Longest path in a DAG / "minimum semesters": process in this order and relax dp[v] = max(dp[v], dp[u] + 1).
// == end ==

// == fenwick ==
// Point add, prefix sum, 0-indexed outside, 1-indexed inside. Counting inversions: scan, query(> x), add(x).
struct BIT {
    int n; vector<ll> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, ll v) { for (i++; i <= n; i += i & -i) t[i] += v; }
    ll sum(int i) const { ll s = 0; for (i++; i > 0; i -= i & -i) s += t[i]; return s; }   // a[0..i]
    ll range(int l, int r) const { return sum(r) - (l ? sum(l - 1) : 0); }
};
ll countInversions(const vector<int>& a) {           // values compressed to 0..n-1 first
    vector<int> v = a; sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());
    BIT b(v.size()); ll inv = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int x = lower_bound(v.begin(), v.end(), a[i]) - v.begin();
        inv += i - b.sum(x);                           // earlier elements strictly greater than a[i]
        b.add(x, 1);
    }
    return inv;
}
// == end ==

// == segment_tree ==
// Range add, range max (lazy). Change "max" and the identity to get range min or range sum.
struct SegTree {
    int n; vector<ll> mx, lz;
    SegTree(const vector<ll>& a) : n(a.size()), mx(4 * n), lz(4 * n, 0) { build(1, 0, n - 1, a); }
    void build(int x, int l, int r, const vector<ll>& a) {
        if (l == r) { mx[x] = a[l]; return; }
        int m = (l + r) / 2; build(2*x, l, m, a); build(2*x+1, m+1, r, a); mx[x] = max(mx[2*x], mx[2*x+1]);
    }
    void push(int x) { for (int c : {2*x, 2*x+1}) { mx[c] += lz[x]; lz[c] += lz[x]; } lz[x] = 0; }
    void add(int ql, int qr, ll v, int x, int l, int r) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { mx[x] += v; lz[x] += v; return; }
        push(x); int m = (l + r) / 2;
        add(ql, qr, v, 2*x, l, m); add(ql, qr, v, 2*x+1, m+1, r); mx[x] = max(mx[2*x], mx[2*x+1]);
    }
    ll query(int ql, int qr, int x, int l, int r) {
        if (qr < l || r < ql) return LLONG_MIN;
        if (ql <= l && r <= qr) return mx[x];
        push(x); int m = (l + r) / 2;
        return max(query(ql, qr, 2*x, l, m), query(ql, qr, 2*x+1, m+1, r));
    }
    void add(int l, int r, ll v) { add(l, r, v, 1, 0, n - 1); }
    ll query(int l, int r) { return query(l, r, 1, 0, n - 1); }
};
// == end ==

// == modular ==
ll power(ll b, ll e, ll m = MOD) { ll r = 1; b %= m; if (b < 0) b += m; while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; } return r; }
ll inv(ll a) { return power(a, MOD - 2); }                 // MOD must be prime
struct Comb {                                              // nCr in O(1) after O(N) setup
    vector<ll> f, fi;
    Comb(int N) : f(N + 1), fi(N + 1) {
        f[0] = 1; for (int i = 1; i <= N; i++) f[i] = f[i-1] * i % MOD;
        fi[N] = inv(f[N]); for (int i = N; i > 0; i--) fi[i-1] = fi[i] * i % MOD;
    }
    ll C(int n, int r) const { return (r < 0 || r > n) ? 0 : f[n] * fi[r] % MOD * fi[n-r] % MOD; }
};
// Subtraction: ((a - b) % MOD + MOD) % MOD. Never divide under a modulus; multiply by inv().
// == end ==

// == sieve ==
// Smallest prime factor for every number up to N; factorise any x <= N in O(log x).
vector<int> buildSpf(int N) {
    vector<int> spf(N + 1, 0);
    for (int i = 2; i <= N; i++) if (!spf[i]) for (int j = i; j <= N; j += i) if (!spf[j]) spf[j] = i;
    return spf;
}
vector<pair<int,int>> factorise(int x, const vector<int>& spf) {   // {prime, exponent}
    vector<pair<int,int>> f;
    while (x > 1) { int p = spf[x], e = 0; while (x % p == 0) { x /= p; e++; } f.push_back({p, e}); }
    return f;
}
// All divisors of x: loop i*i <= x and take i and x/i. gcd: std::gcd, lcm: a / gcd(a,b) * b.
// == end ==

// == kmp_z ==
// Z-function: z[i] = longest common prefix of s and s[i..]. Pattern search: z of (p + '#' + s).
vector<int> zFunction(const string& s) {
    int n = s.size(); vector<int> z(n, 0); if (n) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}
// KMP prefix function: pi[i] = longest proper border of s[0..i]. Smallest period = n - pi[n-1].
vector<int> prefixFunction(const string& s) {
    int n = s.size(); vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i-1];
        while (k && s[i] != s[k]) k = pi[k-1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}
// == end ==

// == lis ==
// Length of the longest strictly increasing subsequence, O(n log n). Non-decreasing: use upper_bound.
int lisLength(const vector<ll>& a) {
    vector<ll> tails;
    for (ll x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x); else *it = x;
    }
    return tails.size();
}
// == end ==

// == knapsack ==
// 0/1 knapsack, max value with weight <= W. Loop w DOWN so each item is used once (UP = unlimited copies).
ll knapsack01(const vector<int>& wt, const vector<ll>& val, int W) {
    vector<ll> dp(W + 1, 0);
    for (size_t i = 0; i < wt.size(); i++)
        for (int w = W; w >= wt[i]; w--) dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    return dp[W];
}
// Count subsets with sum exactly S: dp[0] = 1; dp[s] += dp[s - x] (s going down), mod if asked.
// == end ==

// == two_strings_dp ==
// Edit distance; the same table shape gives LCS (match: +1 from diagonal, else max of up/left).
int editDistance(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = a[i-1] == b[j-1] ? dp[i-1][j-1] : 1 + min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]});
    return dp[n][m];
}
// == end ==

// == interval_dp ==
// dp[l][r] over increasing length; try every split k. Example: minimum cost to merge a line of piles
// where merging two neighbours costs their total (like matrix-chain / LC 1000 with k = 2).
ll mergePiles(const vector<ll>& a) {
    int n = a.size(); vector<ll> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i+1] = pre[i] + a[i];
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1; dp[l][r] = LLONG_MAX;
            for (int k = l; k < r; k++) dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r]);
            dp[l][r] += pre[r+1] - pre[l];
        }
    return dp[0][n-1];
}
// == end ==

// == bitmask_dp ==
// Travelling salesman / "visit every node once" for n <= 15..20: dp[mask][last].
ll shortestHamiltonianFrom0(const vector<vector<ll>>& d) {
    int n = d.size(); const ll BIG = LLONG_MAX / 4;
    vector<vector<ll>> dp(1 << n, vector<ll>(n, BIG));
    dp[1][0] = 0;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int u = 0; u < n; u++) {
            if (!(mask >> u & 1) || dp[mask][u] >= BIG) continue;
            for (int v = 0; v < n; v++) if (!(mask >> v & 1))
                dp[mask | 1 << v][v] = min(dp[mask | 1 << v][v], dp[mask][u] + d[u][v]);
        }
    ll best = BIG;
    for (int u = 0; u < n; u++) best = min(best, dp[(1 << n) - 1][u]);
    return best;
}
// Iterate submasks of mask: for (int s = mask; s; s = (s - 1) & mask).
// == end ==

// == digit_dp ==
// Count x in [0, N] whose digit sum is divisible by k. State: position, sum mod k, tight flag.
ll countDigitSumDiv(ll N, int k) {
    string s = to_string(N); int L = s.size();
    vector<vector<array<ll,2>>> memo(L, vector<array<ll,2>>(k, {-1, -1}));
    function<ll(int,int,int)> go = [&](int pos, int rem, int tight) -> ll {
        if (pos == L) return rem == 0;
        ll &res = memo[pos][rem][tight];
        if (res != -1) return res;
        res = 0; int lim = tight ? s[pos] - '0' : 9;
        for (int d = 0; d <= lim; d++) res += go(pos + 1, (rem + d) % k, tight && d == lim);
        return res;
    };
    return go(0, 0, 1);              // includes 0; for [A, B] use f(B) - f(A - 1)
}
// == end ==

// == lca ==
// Binary lifting on a rooted tree (root 0). up[j][v] = 2^j-th ancestor.
struct LCA {
    int LOG; vector<vector<int>> up; vector<int> depth;
    LCA(const vector<vector<int>>& adj) {
        int n = adj.size(); LOG = 1; while ((1 << LOG) < n) LOG++;
        up.assign(LOG + 1, vector<int>(n, 0)); depth.assign(n, 0);
        vector<int> st = {0}, seen(n, 0); seen[0] = 1;
        while (!st.empty()) {                       // iterative DFS: no stack overflow on a 1e5 chain
            int u = st.back(); st.pop_back();
            for (int v : adj[u]) if (!seen[v]) { seen[v] = 1; up[0][v] = u; depth[v] = depth[u] + 1; st.push_back(v); }
        }
        for (int j = 1; j <= LOG; j++) for (int v = 0; v < n; v++) up[j][v] = up[j-1][up[j-1][v]];
    }
    int query(int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        for (int j = LOG; j >= 0; j--) if (depth[a] - (1 << j) >= depth[b]) a = up[j][a];
        if (a == b) return a;
        for (int j = LOG; j >= 0; j--) if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
        return up[0][a];
    }
    int dist(int a, int b) { return depth[a] + depth[b] - 2 * depth[query(a, b)]; }
};
// == end ==

// == matrix_power ==
// Linear recurrence with n up to 1e18: build a k x k transition matrix and raise it to the n-th power.
using Mat = vector<vector<ll>>;
Mat mul(const Mat& A, const Mat& B) {
    int n = A.size(), m = B[0].size(), k = B.size();
    Mat C(n, vector<ll>(m, 0));
    for (int i = 0; i < n; i++) for (int t = 0; t < k; t++) if (A[i][t])
        for (int j = 0; j < m; j++) C[i][j] = (C[i][j] + A[i][t] * B[t][j]) % MOD;
    return C;
}
Mat matPow(Mat A, ll e) {
    int n = A.size(); Mat R(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) R[i][i] = 1;
    while (e) { if (e & 1) R = mul(R, A); A = mul(A, A); e >>= 1; }
    return R;
}
ll fibMod(ll n) { if (n == 0) return 0; return matPow({{1, 1}, {1, 0}}, n - 1)[0][0]; }
// == end ==

// == xor_trie ==
// Maximum XOR of any pair: insert numbers bit by bit (high to low), greedily walk the opposite bit.
struct XorTrie {
    vector<array<int,2>> ch = {{0, 0}};
    void insert(int x) {
        int u = 0;
        for (int b = 30; b >= 0; b--) {
            int c = x >> b & 1;
            if (!ch[u][c]) { ch[u][c] = ch.size(); ch.push_back({0, 0}); }
            u = ch[u][c];
        }
    }
    int bestXor(int x) const {
        int u = 0, r = 0;
        for (int b = 30; b >= 0; b--) {
            int c = x >> b & 1;
            if (ch[u][c ^ 1]) { r |= 1 << b; u = ch[u][c ^ 1]; } else u = ch[u][c];
        }
        return r;
    }
};
// == end ==

// == xor_basis ==
// Linear basis over GF(2): maximum XOR of any SUBSET, and whether a value is reachable.
struct XorBasis {
    ll b[62] = {};
    bool insert(ll x) {
        for (int i = 61; i >= 0; i--) if (x >> i & 1) {
            if (!b[i]) { b[i] = x; return true; }
            x ^= b[i];
        }
        return false;                    // x was already reachable
    }
    ll maxXor() const { ll r = 0; for (int i = 61; i >= 0; i--) r = max(r, r ^ b[i]); return r; }
};
// == end ==

// == rerooting ==
// Sum of distances from every node to all others (LC 834) in O(n): one DFS down, one pass to reroot.
vector<ll> sumOfDistances(int n, const vector<vector<int>>& adj) {
    vector<int> order, par(n, -1), sz(n, 1); order.reserve(n);
    vector<int> st = {0}; par[0] = 0;
    while (!st.empty()) { int u = st.back(); st.pop_back(); order.push_back(u);
        for (int v : adj[u]) if (par[v] == -1) { par[v] = u; st.push_back(v); } }
    par[0] = -1;
    vector<ll> down(n, 0), ans(n, 0);
    for (int i = n - 1; i > 0; i--) { int u = order[i]; sz[par[u]] += sz[u]; down[par[u]] += down[u] + sz[u]; }
    ans[0] = down[0];
    for (int i = 1; i < n; i++) { int u = order[i]; ans[u] = ans[par[u]] - sz[u] + (n - sz[u]); }
    return ans;
}
// == end ==

// == stress_test ==
// Run this locally when a solution fails hidden tests: compare fast() with a slow but obviously correct brute().
// int main() {
//     mt19937 rng(12345);
//     for (int it = 0; it < 100000; it++) {
//         int n = rng() % 8 + 1;                       // SMALL inputs find bugs fastest
//         vector<ll> a(n); for (auto &x : a) x = (ll)(rng() % 21) - 10;   // include negatives and zeros
//         if (fast(a) != brute(a)) {
//             cout << "MISMATCH n=" << n << " :"; for (ll x : a) cout << ' ' << x;
//             cout << "\nfast=" << fast(a) << " brute=" << brute(a) << '\n'; return 0;
//         }
//     }
//     cout << "all ok\n";
// }
// == end ==

// ------------------------------------------------------------------ tests
static int fails = 0;
#define CHECK(c) do { if (!(c)) { cout << "FAIL line " << __LINE__ << ": " #c "\n"; fails++; } } while (0)
mt19937 rng(7);

int main() {
    { vector<int> w = {1,2,3,4,5,6,7,8,9,10}; CHECK(shipWithinDays(w, 5) == 15);
      vector<int> w2 = {3,2,2,4,1,4}; CHECK(shipWithinDays(w2, 3) == 6); }
    { vector<vector<ll>> a = {{1,2,3},{4,5,6},{7,8,9}}; Prefix2D p(a);
      CHECK(p.sum(0,0,2,2) == 45); CHECK(p.sum(1,1,2,2) == 28); CHECK(p.sum(0,1,1,2) == 16); }
    { auto a = applyRangeAdds(5, {{0,2,1},{1,4,2},{3,3,5}}); CHECK((a == vector<ll>{1,3,3,7,2})); }
    for (int it = 0; it < 300; it++) {                 // sliding window, subarray sum, kadane, stack, deque vs brute
        int n = rng() % 9 + 1; vector<int> a(n); vector<ll> b(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 4; b[i] = (ll)(rng() % 11) - 5; }
        int k = rng() % 3 + 1;
        int bw = 0; for (int l = 0; l < n; l++) { set<int> s; for (int r = l; r < n; r++) { s.insert(a[r]); if ((int)s.size() <= k) bw = max(bw, r-l+1); } }
        CHECK(longestAtMostKDistinct(a, k) == bw);
        ll K = (ll)(rng() % 7) - 3, bc = 0, bk = LLONG_MIN, bm = 0;
        for (int l = 0; l < n; l++) { ll s = 0, mn = LLONG_MAX; for (int r = l; r < n; r++) { s += b[r]; mn = min(mn, b[r]); bc += s == K; bk = max(bk, s); bm += mn; } }
        CHECK(countSubarraysSumK(b, K) == bc); CHECK(maxSubarray(b) == bk); CHECK(sumSubarrayMins(b) == bm);
        int w = rng() % n + 1; auto wm = windowMax(b, w);
        for (int i = 0; i + w <= n; i++) CHECK(wm[i] == *max_element(b.begin() + i, b.begin() + i + w));
        vector<int> c(n); for (auto &x : c) x = rng() % 5; ll inv = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += c[i] > c[j];
        CHECK(countInversions(c) == inv);
        size_t L = 0; for (int m = 0; m < (1 << n); m++) { vector<ll> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(b[i]);
            bool ok = true; for (size_t i = 1; i < s.size(); i++) ok &= s[i-1] < s[i]; if (ok) L = max(L, s.size()); }
        CHECK(lisLength(b) == (int)L);
    }
    { CHECK(kruskal(4, {{1,0,1},{2,1,2},{3,2,3},{10,0,3},{4,0,2}}) == 6); CHECK(kruskal(3, {{1,0,1}}) == -1); }
    { vector<string> g = {"..#", ".#.", "..."}; auto d = bfsGrid(g, 0, 0); CHECK(d[2][2] == 4); CHECK(d[1][2] == 5); CHECK(d[0][2] == -1); }
    { vector<vector<pair<int,ll>>> adj(4); adj[0] = {{1,4},{2,1}}; adj[2] = {{1,2},{3,7}}; adj[1] = {{3,1}};
      auto d = dijkstra(4, adj, 0); CHECK(d[1] == 3); CHECK(d[3] == 4); }
    { vector<vector<int>> adj = {{1,2},{3},{3},{}}; auto o = topoSort(4, adj); CHECK(o.size() == 4 && o[0] == 0 && o[3] == 3);
      vector<vector<int>> cyc = {{1},{0}}; CHECK(topoSort(2, cyc).empty()); }
    for (int it = 0; it < 200; it++) {                 // segment tree vs brute
        int n = rng() % 10 + 1; vector<ll> a(n); for (auto &x : a) x = (ll)(rng() % 21) - 10;
        SegTree st(a);
        for (int q = 0; q < 20; q++) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
            if (rng() % 2) { ll v = (ll)(rng() % 11) - 5; st.add(l, r, v); for (int i = l; i <= r; i++) a[i] += v; }
            else CHECK(st.query(l, r) == *max_element(a.begin() + l, a.begin() + r + 1)); }
        BIT bt(n); vector<ll> raw(n, 0);
        for (int q = 0; q < 20; q++) { int i = rng() % n; ll v = rng() % 9; bt.add(i, v); raw[i] += v;
            int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
            CHECK(bt.range(l, r) == accumulate(raw.begin() + l, raw.begin() + r + 1, 0LL)); }
    }
    { Comb cb(100); CHECK(cb.C(5, 2) == 10); CHECK(cb.C(10, 0) == 1); CHECK(cb.C(3, 5) == 0); CHECK(power(2, 10) == 1024);
      CHECK(inv(2) * 2 % MOD == 1); CHECK(cb.C(100, 50) == 538992043); }
    { auto spf = buildSpf(100); auto f = factorise(84, spf); CHECK((f == vector<pair<int,int>>{{2,2},{3,1},{7,1}})); CHECK(spf[97] == 97); }
    { auto z = zFunction("aabxaab"); CHECK((z == vector<int>{7,1,0,0,3,1,0})); auto pi = prefixFunction("abcabcab");
      CHECK((pi == vector<int>{0,0,0,1,2,3,4,5})); CHECK(8 - pi[7] == 3); }
    { CHECK(knapsack01({1,3,4,5}, {1,4,5,7}, 7) == 9); CHECK(editDistance("horse", "ros") == 3); CHECK(editDistance("intention", "execution") == 5); }
    { CHECK(mergePiles({4,1,1,4}) == 18); CHECK(mergePiles({1,2,3}) == 9); }
    { vector<vector<ll>> d = {{0,1,15,6},{2,0,7,3},{9,6,0,12},{10,4,8,0}}; CHECK(shortestHamiltonianFrom0(d) == 1 + 3 + 8); }
    for (int it = 0; it < 30; it++) { ll N = rng() % 3000; int k = rng() % 7 + 1; ll c = 0;
        for (ll x = 0; x <= N; x++) { int s = 0; for (ll y = x; y; y /= 10) s += y % 10; c += s % k == 0; }
        CHECK(countDigitSumDiv(N, k) == c); }
    { vector<vector<int>> adj(7); auto e = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
      e(0,1); e(0,2); e(1,3); e(1,4); e(2,5); e(5,6); LCA l(adj);
      CHECK(l.query(3,4) == 1); CHECK(l.query(3,6) == 0); CHECK(l.query(5,6) == 5); CHECK(l.dist(4,6) == 5); }
    { CHECK(fibMod(10) == 55); CHECK(fibMod(1) == 1); CHECK(fibMod(90) == 2880067194370816120LL % MOD); }
    for (int it = 0; it < 100; it++) {                 // xor trie and basis vs brute
        int n = rng() % 8 + 1; vector<int> a(n); for (auto &x : a) x = rng() % 64;
        XorTrie t; for (int x : a) t.insert(x); int best = 0, bb = 0;
        for (int x : a) best = max(best, t.bestXor(x));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) bb = max(bb, a[i] ^ a[j]);
        CHECK(best == bb);
        XorBasis xb; for (int x : a) xb.insert(x); ll bs = 0;
        for (int m = 0; m < (1 << n); m++) { ll s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s ^= a[i]; bs = max(bs, s); }
        CHECK(xb.maxXor() == bs);
    }
    { vector<vector<int>> adj(6); auto e = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
      e(0,1); e(0,2); e(2,3); e(2,4); e(2,5); auto r = sumOfDistances(6, adj);
      CHECK((r == vector<ll>{8,12,6,10,10,10})); }
    cout << (fails ? "SOME FAILED" : "ALL TEMPLATES OK") << '\n';
    return fails ? 1 : 0;
}
