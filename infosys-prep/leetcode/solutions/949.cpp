// LC 949 Largest Time for Given Digits
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string largestTimeFromDigits(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int best = -1;                                   // best time in minutes
        do {                                             // try all 24 orderings
            int h = arr[0] * 10 + arr[1], m = arr[2] * 10 + arr[3];
            if (h < 24 && m < 60) best = max(best, h * 60 + m);
        } while (next_permutation(arr.begin(), arr.end()));
        if (best < 0) return "";
        int h = best / 60, m = best % 60;
        return string{char('0' + h / 10), char('0' + h % 10), ':', char('0' + m / 10), char('0' + m % 10)};
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    vector<int> a = {1,2,3,4}, b = {5,5,5,5}, c = {0,0,0,0}, d = {2,0,6,6};
    ok &= s.largestTimeFromDigits(a) == "23:41"; ok &= s.largestTimeFromDigits(b) == "";
    ok &= s.largestTimeFromDigits(c) == "00:00"; ok &= s.largestTimeFromDigits(d) == "06:26";
    cout << (ok ? "OK 949" : "FAIL 949") << endl;
}
