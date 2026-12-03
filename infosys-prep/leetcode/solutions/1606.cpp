// LC 1606 Find Servers That Handled Most Number of Requests
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        set<int> freeSet;                                // ids of idle servers, ordered for "next id >= i%k"
        for (int s = 0; s < k; s++) freeSet.insert(s);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> busy;   // (finish time, id)
        vector<int> handled(k, 0);
        for (int i = 0; i < (int)arrival.size(); i++) {
            long long t = arrival[i];
            while (!busy.empty() && busy.top().first <= t) {   // servers finished by now become free
                freeSet.insert(busy.top().second);
                busy.pop();
            }
            if (freeSet.empty()) continue;               // everyone busy: request dropped
            auto it = freeSet.lower_bound(i % k);        // first free server at or after i % k ...
            if (it == freeSet.end()) it = freeSet.begin();   // ... wrapping around to the start
            int s = *it;
            freeSet.erase(it);
            handled[s]++;
            busy.push({t + load[i], s});
        }
        int mx = *max_element(handled.begin(), handled.end());
        vector<int> res;
        for (int s = 0; s < k; s++) if (handled[s] == mx) res.push_back(s);
        return res;
    }
};
// ---- tests ----
vector<int> brute(int k, vector<int> arr, vector<int> load) {
    vector<long long> endT(k, 0); vector<int> cnt(k, 0);
    for (size_t i = 0; i < arr.size(); i++) for (int d = 0; d < k; d++) { int s = (i + d) % k; if (endT[s] <= arr[i]) { endT[s] = (long long)arr[i] + load[i]; cnt[s]++; break; } }
    int mx = *max_element(cnt.begin(), cnt.end()); vector<int> r; for (int s = 0; s < k; s++) if (cnt[s] == mx) r.push_back(s); return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4,5}, l{5,2,3,3,3}; ok &= Solution().busiestServers(3, a, l) == vector<int>({1}); }
    { vector<int> a{1,2,3,4}, l{1,2,1,2}; ok &= Solution().busiestServers(3, a, l) == vector<int>({0}); }
    { vector<int> a{1,2,3}, l{10,12,11}; ok &= Solution().busiestServers(3, a, l) == vector<int>({0,1,2}); }
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int k = 1 + rng() % 5, n = 1 + rng() % 15; vector<int> a(n), l(n); int t = 0;
        for (int i = 0; i < n; i++) { t += 1 + rng() % 3; a[i] = t; l[i] = 1 + rng() % 8; }
        if (Solution().busiestServers(k, a, l) != brute(k, a, l)) ok = false;
    }
    cout << (ok ? "OK 1606" : "FAIL 1606") << "\n";
}
