// LC 2197 Replace Non-Coprime Numbers in Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> replaceNonCoprimes(vector<int>& nums) {
        vector<int> st;                                  // finished prefix: neighbours are coprime
        for (int x : nums) {
            long long cur = x;
            // a merged value can become non-coprime with earlier elements, so keep merging leftwards
            while (!st.empty()) {
                long long g = __gcd((long long)st.back(), cur);
                if (g == 1) break;
                cur = st.back() / g * cur;               // lcm, divide first to avoid overflow
                st.pop_back();
            }
            st.push_back((int)cur);
        }
        return st;
    }
};
// ---- tests ----
vector<int> brute(vector<long long> a) {   // repeatedly merge the first adjacent non-coprime pair
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t i = 0; i + 1 < a.size(); i++) { long long g = __gcd(a[i], a[i + 1]); if (g > 1) { a[i] = a[i] / g * a[i + 1]; a.erase(a.begin() + i + 1); changed = true; break; } }
    }
    return vector<int>(a.begin(), a.end());
}
int main() {
    bool ok = true;
    { vector<int> a{6,4,3,2,7,6,2}; ok &= Solution().replaceNonCoprimes(a) == vector<int>({12,7,6}); }
    { vector<int> a{2,2,1,1,3,3,3}; ok &= Solution().replaceNonCoprimes(a) == vector<int>({2,1,1,3}); }
    mt19937 rng(30);
    int pr[] = {1, 2, 3, 5, 7, 4, 6, 9, 10, 15, 11, 13};
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = pr[rng() % 12];
        vector<long long> b(a.begin(), a.end());
        if (Solution().replaceNonCoprimes(a) != brute(b)) ok = false;
    }
    cout << (ok ? "OK 2197" : "FAIL 2197") << "\n";
}
