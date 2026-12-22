class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = static_cast<int>(heightMap.size());
        if (m < 3) return 0;
        int n = static_cast<int>(heightMap[0].size());
        if (n < 3) return 0;

        using Cell = tuple<int, int, int>; // {height, r, c}
        priority_queue<Cell, vector<Cell>, greater<Cell>> pq;
        vector<vector<bool>> visited(m, vector<bool>(n, false));

        // Push all boundary cells as initial walls
        for (int r = 0; r < m; ++r) {
            pq.emplace(heightMap[r][0], r, 0);
            visited[r][0] = true;
            pq.emplace(heightMap[r][n - 1], r, n - 1);
            visited[r][n - 1] = true;
        }
        for (int c = 1; c < n - 1; ++c) {
            pq.emplace(heightMap[0][c], 0, c);
            visited[0][c] = true;
            pq.emplace(heightMap[m - 1][c], m - 1, c);
            visited[m - 1][c] = true;
        }

        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int water = 0;

        while (!pq.empty()) {
            auto [h, r, c] = pq.top();
            pq.pop();

            for (const auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n || visited[nr][nc]) {
                    continue;
                }
                visited[nr][nc] = true;

                int nh = heightMap[nr][nc];
                if (nh < h) {
                    water += h - nh;
                }
                // Effective boundary height propagates inward
                pq.emplace(max(h, nh), nr, nc);
            }
        }

        return water;
    }
};