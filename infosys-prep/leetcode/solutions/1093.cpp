// LC 1093 Statistics from a Large Sample
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<double> sampleStats(vector<int>& count) {
        long long total = 0, sum = 0;
        int mn = -1, mx = 0, mode = 0;
        for (int v = 0; v < 256; v++) {
            if (!count[v]) continue;
            if (mn < 0) mn = v;
            mx = v;
            total += count[v];
            sum += (long long)v * count[v];             // up to 255 * 1e9: needs long long
            if (count[v] > count[mode]) mode = v;
        }
        // median = average of the values at 0-based positions (total-1)/2 and total/2
        auto kth = [&](long long k) {                   // value at 0-based position k
            for (int v = 0; v < 256; v++) { if (k < count[v]) return v; k -= count[v]; }
            return 255;
        };
        double median = (kth((total - 1) / 2) + kth(total / 2)) / 2.0;
        return {(double)mn, (double)mx, (double)sum / total, median, (double)mode};
    }
};
// ---- tests ----
bool close(const vector<double>& a, const vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) if (fabs(a[i] - b[i]) > 1e-5) return false;
    return true;
}
vector<double> brute(const vector<int>& c) {
    vector<int> s; for (int v = 0; v < 256; v++) for (int t = 0; t < c[v]; t++) s.push_back(v);
    int n = s.size(); double sum = 0; for (int x : s) sum += x;
    int mode = 0; for (int v = 0; v < 256; v++) if (c[v] > c[mode]) mode = v;
    double med = n % 2 ? s[n / 2] : (s[n / 2 - 1] + s[n / 2]) / 2.0;
    return {(double)s[0], (double)s.back(), sum / n, med, (double)mode};
}
int main() {
    bool ok = true;
    { vector<int> c(256, 0); c[1] = 1; c[2] = 3; c[3] = 4; ok &= close(Solution().sampleStats(c), {1.0, 3.0, 2.375, 2.5, 3.0}); }
    { vector<int> c(256, 0); c[1] = 4; c[2] = 3; c[3] = 2; c[4] = 2; ok &= close(Solution().sampleStats(c), {1.0, 4.0, 24.0 / 11, 2.0, 1.0}); }
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        vector<int> c(256, 0); int k = 1 + rng() % 6;
        for (int t = 0; t < k; t++) c[rng() % 256] += 1 + rng() % 5;
        int top = rng() % 256; c[top] = 6 + rng() % 3;   // make the mode unique
        for (int v = 0; v < 256; v++) if (v != top && c[v] >= c[top]) c[v] = c[top] - 1;
        if (!close(Solution().sampleStats(c), brute(c))) ok = false;
    }
    cout << (ok ? "OK 1093" : "FAIL 1093") << "\n";
}
