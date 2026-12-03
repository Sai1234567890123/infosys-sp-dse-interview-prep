// LC 739 Daily Temperatures
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> res(n, 0), st;   // st: indices of days still waiting, temperatures non-increasing
        for (int i = 0; i < n; i++) {
            // day i is the first warmer day for every colder day on top of the stack
            while (!st.empty() && temperatures[st.back()] < temperatures[i]) {
                res[st.back()] = i - st.back();
                st.pop_back();
            }
            st.push_back(i);
        }
        return res;   // days left on the stack keep 0
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& a) {
    int n = a.size(); vector<int> r(n, 0);
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[j] > a[i]) { r[i] = j - i; break; }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{73,74,75,71,69,72,76,73}; ok &= Solution().dailyTemperatures(a) == vector<int>{1,1,4,2,1,1,0,0}; }
    { vector<int> a{30,40,50,60}; ok &= Solution().dailyTemperatures(a) == vector<int>{1,1,1,0}; }
    { vector<int> a{30,60,90}; ok &= Solution().dailyTemperatures(a) == vector<int>{1,1,0}; }
    if (!ok) { cout << "FAIL 739 examples\n"; return 0; }
    mt19937 rng(43);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 30 + rng() % 6;
        if (Solution().dailyTemperatures(a) != brute(a)) { ok = false; break; }
    }
    cout << (ok ? "OK 739" : "FAIL 739 brute") << "\n";
}
