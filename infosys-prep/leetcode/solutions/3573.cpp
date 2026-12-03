// LC 3573 Best Time to Buy and Sell Stock V
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumProfit(vector<int>& prices, int k) {
        const long long NEG = LLONG_MIN / 4;
        // free_[j]: best profit with j finished transactions and nothing open
        // lng[j] / shrt[j]: best profit while transaction j is open as a normal buy / a short sell
        vector<long long> free_(k + 1, NEG), lng(k + 1, NEG), shrt(k + 1, NEG);
        free_[0] = 0;
        for (int p : prices) {
            for (int j = k; j >= 1; j--) {           // high j first: today's close is not reused to open today
                free_[j] = max({free_[j], lng[j] + p, shrt[j] - p});   // close transaction j today
                lng[j]   = max(lng[j], free_[j - 1] - p);              // open j by buying
                shrt[j]  = max(shrt[j], free_[j - 1] + p);             // open j by short selling
            }
        }
        return *max_element(free_.begin(), free_.end());
    }
};
// ---- tests ----
long long best;
void rec(vector<int>& p, int day, int left, long long prof) {    // enumerate all disjoint transactions
    best = max(best, prof);
    if (left == 0) return;
    for (int i = day; i < (int)p.size(); i++)
        for (int j = i + 1; j < (int)p.size(); j++)
            rec(p, j + 1, left - 1, prof + abs(p[j] - p[i]));     // next one starts strictly after j
}
long long brute(vector<int>& p, int k) { best = 0; rec(p, 0, k, 0); return best; }
int main() {
    bool ok = true;
    { vector<int> p{1,7,9,8,2}; ok &= Solution().maximumProfit(p, 2) == 14; }
    { vector<int> p{12,16,19,19,8,1,19,13,9}; ok &= Solution().maximumProfit(p, 3) == 36; }
    mt19937 rng(109);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8, k = 1 + rng() % (n / 2); vector<int> p(n); for (auto& x : p) x = 1 + rng() % 20;
        if (Solution().maximumProfit(p, k) != brute(p, k)) { ok = false; cout << "FAIL 3573 case\n"; }
    }
    cout << (ok ? "OK 3573" : "FAIL 3573") << "\n";
}
