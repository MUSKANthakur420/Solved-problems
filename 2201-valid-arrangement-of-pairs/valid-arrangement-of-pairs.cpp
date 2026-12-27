class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        map<int, vector<int>> adj;
        map<int, int> indeg;
        map<int, int> outdeg;
        for (auto it : pairs) {
            indeg[it[1]]++;
            outdeg[it[0]]++;
            adj[it[0]].push_back(it[1]);
        }
        int start = pairs[0][0];
        for (auto it : pairs) {
            int node = it[0];
            if (outdeg[node] - indeg[node] == 1) {
                start = node;
                break;
            }
        }
        vector<int> st, ans;
        st.push_back(start);
        while (!st.empty()) {
            int node = st.back();
            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                st.push_back(next);
            }
            else{
            ans.push_back(node);
            st.pop_back();
            }

        }
        reverse(ans.begin(), ans.end());
        vector<vector<int>> res;
        for (int i = 0; (i + 1) < ans.size(); i++) {
            res.push_back({ans[i], ans[i + 1]});
        }
        return res;
    }
};