// LC 907 Sum of Subarray Minimums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        const long long MOD = 1e9 + 7;
        int n = arr.size();
        vector<int> left(n), right(n), st;
        // left[i]: choices of start so arr[i] is the min (previous element < arr[i] stops it)
        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.back()] >= arr[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }
        st.clear();
        // right[i]: choices of end (next element <= arr[i] stops it; ties go to the leftmost min)
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.back()] > arr[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }
        long long sum = 0;
        for (int i = 0; i < n; i++) sum = (sum + (long long)arr[i] * left[i] % MOD * right[i]) % MOD;
        return (int)sum;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    long long s = 0; int n = a.size();
    for (int i = 0; i < n; i++) { int mn = INT_MAX; for (int j = i; j < n; j++) { mn = min(mn, a[j]); s += mn; } }
    return (int)(s % 1000000007);
}
int main() {
    bool ok = true;
    { vector<int> a{3,1,2,4}; ok &= Solution().sumSubarrayMins(a) == 17; }
    { vector<int> a{11,81,94,43,3}; ok &= Solution().sumSubarrayMins(a) == 444; }
    mt19937 rng(101);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 5;
        if (Solution().sumSubarrayMins(a) != brute(a)) ok = false;
    }
    { vector<int> a(30000); for (int i = 0; i < 30000; i++) a[i] = 30000 - (i % 7); ok &= Solution().sumSubarrayMins(a) == brute(a); }
    cout << (ok ? "OK 907" : "FAIL 907") << "\n";
}
