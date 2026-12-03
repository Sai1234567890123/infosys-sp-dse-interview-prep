// LC 3457 Eat Pizzas!
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxWeight(vector<int>& pizzas) {
        sort(pizzas.begin(), pizzas.end());
        int n = pizzas.size(), days = n / 4;
        int odd = (days + 1) / 2, even = days / 2;      // odd days gain Z (max), even days gain Y (2nd max)
        long long ans = 0;
        int i = n - 1;
        for (int d = 0; d < odd; d++) ans += pizzas[i--];   // the largest values become the odd-day maxima
        for (int d = 0; d < even; d++) {
            i--;                                        // spend the next largest as Z
            ans += pizzas[i--];                         // and gain the one just below it as Y
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    sort(a.begin(), a.end()); long long best = 0; int n = a.size();
    do {
        long long s = 0;
        for (int d = 0; d < n / 4; d++) {
            vector<int> g(a.begin() + 4 * d, a.begin() + 4 * d + 4); sort(g.begin(), g.end());
            s += (d % 2 == 0) ? g[3] : g[2];
        }
        best = max(best, s);
    } while (next_permutation(a.begin(), a.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5,6,7,8}; ok &= Solution().maxWeight(a) == 14; }
    { vector<int> a{2,1,1,1,1,1,1,1}; ok &= Solution().maxWeight(a) == 3; }
    mt19937 rng(3457);
    for (int it = 0; it < 200 && ok; it++) {
        int n = (rng() % 3 == 0) ? 4 : 8; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 9;
        vector<int> b = a;
        if (Solution().maxWeight(a) != brute(b)) ok = false;
    }
    cout << (ok ? "OK 3457" : "FAIL 3457") << endl;
}
