// LC 690 Employee Importance
#include <bits/stdc++.h>
using namespace std;
// Definition for Employee (as given by LeetCode).
class Employee {
public:
    int id;
    int importance;
    vector<int> subordinates;
};
class Solution {
public:
    int getImportance(vector<Employee*> employees, int id) {
        unordered_map<int, Employee*> byId;   // id -> employee, so each lookup is O(1)
        for (Employee* e : employees) byId[e->id] = e;
        int total = 0;
        vector<int> st{id};                    // iterative DFS over the subordinate tree
        while (!st.empty()) {
            Employee* e = byId[st.back()]; st.pop_back();
            total += e->importance;
            for (int s : e->subordinates) st.push_back(s);
        }
        return total;
    }
};
// ---- tests ----
vector<Employee*> make(const vector<tuple<int,int,vector<int>>>& data) {
    vector<Employee*> v;
    for (auto &[id, imp, subs] : data) { Employee* e = new Employee(); e->id = id; e->importance = imp; e->subordinates = subs; v.push_back(e); }
    return v;
}
int main() {
    bool ok = true;
    ok &= Solution().getImportance(make({{1,5,{2,3}},{2,3,{}},{3,3,{}}}), 1) == 11;
    ok &= Solution().getImportance(make({{1,2,{5}},{5,-3,{}}}), 5) == -3;
    cout << (ok ? "OK 690" : "FAIL 690") << "\n";
}
