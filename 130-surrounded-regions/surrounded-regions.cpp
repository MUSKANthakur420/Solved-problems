class Solution {
public:
    void dfs(int i, int j, vector<vector<char>>& board,
             vector<vector<int>>& vis) {
        vis[i][j] = 1;
        vector<int> drow = {0, 1, 0, -1};
        vector<int> dcol = {1, 0, -1, 0};
        for (int k = 0; k < 4; k++) {
            int dx = drow[k] + i;
            int dy = dcol[k] + j;
            if (dx >= 0 && dy >= 0 && dx < board.size() &&
                dy < board[0].size() && board[dx][dy] == 'O' && !vis[dx][dy]) {
                dfs(dx, dy, board, vis);
            }
        }
    }
    void solve(vector<vector<char>>& board) {
        int m = board.size(), n = board[0].size();
        vector<vector<int>> vis(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if ((i == 0 || j == n - 1 || j == 0 || i == m - 1) &&
                    board[i][j] == 'O' && !vis[i][j])
                    dfs(i, j, board, vis);
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (!vis[i][j] && board[i][j] == 'O') {
                    board[i][j] = 'X';
                }
            }
        }
    }
};