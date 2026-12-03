// LC 1801 Number of Orders in the Backlog
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getNumberOfBacklogOrders(vector<vector<int>>& orders) {
        priority_queue<pair<int, long long>> buy;                                         // max price first
        priority_queue<pair<int, long long>, vector<pair<int, long long>>, greater<>> sell; // min price first
        for (auto& o : orders) {
            int p = o[0]; long long a = o[1];
            if (o[2] == 0) {                       // buy: match cheapest sells with price <= p
                while (a > 0 && !sell.empty() && sell.top().first <= p) {
                    auto t = sell.top(); sell.pop();
                    long long use = min(a, t.second);
                    a -= use; t.second -= use;
                    if (t.second > 0) sell.push(t);
                }
                if (a > 0) buy.push({p, a});
            } else {                               // sell: match highest buys with price >= p
                while (a > 0 && !buy.empty() && buy.top().first >= p) {
                    auto t = buy.top(); buy.pop();
                    long long use = min(a, t.second);
                    a -= use; t.second -= use;
                    if (t.second > 0) buy.push(t);
                }
                if (a > 0) sell.push({p, a});
            }
        }
        long long total = 0;
        while (!buy.empty()) { total += buy.top().second; buy.pop(); }
        while (!sell.empty()) { total += sell.top().second; sell.pop(); }
        return total % 1000000007;
    }
};
// ---- tests ----
long long brute(vector<vector<int>> orders) {   // one unit at a time
    multiset<int> b, s;
    for (auto& o : orders) for (int t = 0; t < o[1]; t++) {
        if (o[2] == 0) { if (!s.empty() && *s.begin() <= o[0]) s.erase(s.begin()); else b.insert(o[0]); }
        else { if (!b.empty() && *b.rbegin() >= o[0]) b.erase(prev(b.end())); else s.insert(o[0]); }
    }
    return b.size() + s.size();
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{10,5,0},{15,2,1},{25,1,1},{30,4,0}}; ok &= s.getNumberOfBacklogOrders(a) == 6;
    vector<vector<int>> b = {{7,1000000000,1},{15,3,0},{5,999999995,0},{5,1,1}}; ok &= s.getNumberOfBacklogOrders(b) == 999999984;
    mt19937 rng(2);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 8 + 1; vector<vector<int>> o;
        for (int i = 0; i < n; i++) o.push_back({(int)(rng() % 10 + 1), (int)(rng() % 6 + 1), (int)(rng() % 2)});
        if (s.getNumberOfBacklogOrders(o) != brute(o)) ok = false;
    }
    cout << (ok ? "OK 1801" : "FAIL 1801") << endl;
}
