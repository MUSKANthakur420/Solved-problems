class disjointset {
    vector<int> parent, rank;

public:
    disjointset(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    int findupar(int n) {
        if (n == parent[n])
            return n;
        return parent[n] = findupar(parent[n]);
    }
    void unionbyrank(int u, int v) {
        int ulp_u = findupar(u);
        int ulp_v = findupar(v);
        if (ulp_u == ulp_v)
            return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        } else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        } else if (rank[ulp_u] == rank[ulp_v]) {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }
};
class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        disjointset ds(n);
        for (int i = 0; i < accounts.size(); i++) {
            set<string> st(accounts[i].begin() + 1, accounts[i].end());
            for (int j = i + 1; j < accounts.size(); j++) {
                for (int k = 1; k < accounts[j].size(); k++) {
                    string x = accounts[j][k];
                    if (st.find(x) != st.end()) {
                        ds.unionbyrank(i, j);
                        break;
                    }
                }
            }
        }
        unordered_map<int, vector<vector<string>>> ans;
        for (int i = 0; i < accounts.size(); i++) {
            set<string> st;
            st.insert(accounts[i].begin()+1, accounts[i].end());
            vector<string> temp(st.begin(), st.end());
            ans[ds.findupar(i)].push_back(temp);
        }
        vector<vector<string>> res;
        map<int, int> vis;
        for (auto it : ans) {
            set<string> st;
            vector<string> x;
            for (auto acc : it.second) {
                st.insert(acc.begin(), acc.end());
            }
            if (!st.empty()) {
                x.push_back(accounts[it.first][0]);
                for (auto email : st) {
                    x.push_back(email);
                }
                res.push_back(x);
            }
        }
        return res;
    }
};