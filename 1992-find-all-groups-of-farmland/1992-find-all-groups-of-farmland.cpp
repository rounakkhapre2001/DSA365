class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> ans;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] == 1) {
                    int bottom = r;
                    while (bottom + 1 < m && land[bottom + 1][c] == 1) {
                        ++bottom;
                    }

                    int right = c;
                    while (right + 1 < n && land[r][right + 1] == 1) {
                        ++right;
                    }

                    for (int i = r; i <= bottom; ++i) {
                        for (int j = c; j <= right; ++j) {
                            land[i][j] = 0;
                        }
                    }

                    ans.push_back({r, c, bottom, right});
                }
            }
        }

        return ans;
    }
};