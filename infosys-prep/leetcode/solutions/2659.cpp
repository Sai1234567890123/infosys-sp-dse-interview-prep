// LC 2659 Make Array Empty
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countOperationsToEmptyArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums[a] < nums[b]; });  // removal order
        long long ans = n;                               // one removal per element
        for (int i = 1; i < n; i++)
            // next smallest lies before the previous one -> we wrap around once,
            // rotating past every element still left (n - i of them)
            if (idx[i] < idx[i - 1]) ans += n - i;
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    deque<int> d(a.begin(), a.end()); long long ops = 0;
    while (!d.empty()) { ops++; if (d.front() == *min_element(d.begin(), d.end())) d.pop_front(); else { d.push_back(d.front()); d.pop_front(); } }
    return ops;
}
int main() {
    bool ok = true; Solution s;
    vector<int> a = {3,4,-1}, b = {1,2,4,3}, c = {1,2,3};
    ok &= s.countOperationsToEmptyArray(a) == 5; ok &= s.countOperationsToEmptyArray(b) == 5; ok &= s.countOperationsToEmptyArray(c) == 3;
    mt19937 rng(14);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 9 + 1; vector<int> v(n); iota(v.begin(), v.end(), -3); shuffle(v.begin(), v.end(), rng);
        if (s.countOperationsToEmptyArray(v) != brute(v)) ok = false;
    }
    cout << (ok ? "OK 2659" : "FAIL 2659") << endl;
}
