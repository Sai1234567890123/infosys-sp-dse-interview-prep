// LC 2512 Reward Top K Students
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> topStudents(vector<string>& positive_feedback, vector<string>& negative_feedback, vector<string>& report, vector<int>& student_id, int k) {
        unordered_set<string> pos(positive_feedback.begin(), positive_feedback.end());
        unordered_set<string> neg(negative_feedback.begin(), negative_feedback.end());
        int n = report.size();
        vector<pair<int,int>> rank(n);                 // (-points, id): sorts best first, ties by smaller id
        for (int i = 0; i < n; i++) {
            int pts = 0;
            stringstream ss(report[i]);
            string w;
            while (ss >> w) {
                if (pos.count(w)) pts += 3;
                else if (neg.count(w)) pts -= 1;
            }
            rank[i] = {-pts, student_id[i]};
        }
        partial_sort(rank.begin(), rank.begin() + k, rank.end());   // only the first k need ordering
        vector<int> res;
        for (int i = 0; i < k; i++) res.push_back(rank[i].second);
        return res;
    }
};
// ---- tests ----
vector<int> brute(vector<string> P, vector<string> N, vector<string> R, vector<int> id, int k) {
    int n = R.size(); vector<int> pts(n, 0);
    for (int i = 0; i < n; i++) {
        string cur; R[i] += ' ';
        for (char c : R[i]) {
            if (c != ' ') { cur += c; continue; }
            for (auto& p : P) if (p == cur) pts[i] += 3;
            for (auto& q : N) if (q == cur) pts[i] -= 1;
            cur.clear();
        }
    }
    vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return pts[a] != pts[b] ? pts[a] > pts[b] : id[a] < id[b]; });
    vector<int> r; for (int i = 0; i < k; i++) r.push_back(id[ord[i]]);
    return r;
}
int main() {
    bool ok = true;
    vector<string> P{"smart","brilliant","studious"}, N{"not"};
    { vector<string> R{"this student is studious","the student is smart"}; vector<int> id{1,2};
      ok &= Solution().topStudents(P, N, R, id, 2) == vector<int>({1,2}); }
    { vector<string> R{"this student is not studious","the student is smart"}; vector<int> id{1,2};
      ok &= Solution().topStudents(P, N, R, id, 2) == vector<int>({2,1}); }
    mt19937 rng(28);
    vector<string> words{"aa","bb","cc","dd","ee"};
    for (int it = 0; it < 400 && ok; it++) {
        vector<string> p{"aa","bb"}, q{"cc"};
        int n = 1 + rng() % 7; vector<string> R(n); vector<int> id(n);
        for (int i = 0; i < n; i++) { int w = 1 + rng() % 4; for (int j = 0; j < w; j++) R[i] += (j ? " " : "") + words[rng() % 5]; }
        iota(id.begin(), id.end(), 1); shuffle(id.begin(), id.end(), rng);
        int k = 1 + rng() % n;
        if (Solution().topStudents(p, q, R, id, k) != brute(p, q, R, id, k)) ok = false;
    }
    cout << (ok ? "OK 2512" : "FAIL 2512") << "\n";
}
