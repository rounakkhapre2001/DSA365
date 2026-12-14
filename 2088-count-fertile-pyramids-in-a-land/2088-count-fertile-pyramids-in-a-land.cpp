class Solution {
    int countDirectional(const vector<vector<int>>& grid, int dir) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<vector<int>> dp(m, vector<int>(n, 0));
        int total = 0;

        int startRow = (dir == 1) ? m - 1 : 0;
        int endRow = (dir == 1) ? -1 : m;
        int step = (dir == 1) ? -1 : 1;

        for (int r = startRow; r != endRow; r += step) {
            int nr = r + dir;
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    dp[r][c] = 0;
                    continue;
                }
                if (nr >= 0 && nr < m && c - 1 >= 0 && c + 1 < n) {
                    dp[r][c] = 1 + min({dp[nr][c - 1], dp[nr][c], dp[nr][c + 1]});
                } else {
                    dp[r][c] = 1;
                }
                if (dp[r][c] > 1) {
                    total += dp[r][c] - 1;
                }
            }
        }

        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }
        return countDirectional(grid, 1) + countDirectional(grid, -1);
    }
};