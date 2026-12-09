class Solution {
public:
    class disjointset {
        vector<int> parent, rank;

    public:
        disjointset(int n) {
            parent.resize(n + 1);
            rank.resize(n + 1, 0);
            for (int i = 0; i < n; i++)
                parent[i] = i;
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
            if (rank[ulp_u] == rank[ulp_v]) {
                rank[ulp_u]++;
                parent[ulp_v] = ulp_u;
            } else if (rank[ulp_u] < rank[ulp_v]) {
                parent[ulp_u] = ulp_v;
            } else {
                parent[ulp_v] = ulp_u;
            }
        }
    };
    int removeStones(vector<vector<int>>& arr) {
        int row = 0;
        int col = 0;
        map<int, int> mp;
        for (auto it : arr) {
            row = max(row, it[0]);
            col = max(col, it[1]);
        }
        disjointset ds(row + col + 2);
        int cnt = 0;
        for (auto it : arr) {
            int i = it[0];
            int j = row + it[1] + 1;
            ds.unionbyrank(i, j);
            mp[i] = 1;
            mp[j] = 1;
        }
        for (auto it : mp) {
            if (ds.findupar(it.first) == it.first)
                cnt++;
        }
        return arr.size() - cnt;
    }
};