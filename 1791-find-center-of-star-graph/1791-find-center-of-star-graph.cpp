class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int u0 = edges[0][0];
        int v0 = edges[0][1];
        if (u0 == edges[1][0] || u0 == edges[1][1]) {
            return u0;
        }
        return v0;
    }
};