class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;
        adj.reserve(pairs.size() * 2);
        outDeg.reserve(pairs.size() * 2);
        inDeg.reserve(pairs.size() * 2);

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            ++outDeg[u];
            ++inDeg[v];
        }

        int start = pairs[0][0];
        for (const auto& [u, deg] : outDeg) {
            if (deg - inDeg[u] == 1) {
                start = u;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<int> stk = {start};

        while (!stk.empty()) {
            int u = stk.back();
            auto it = adj.find(u);
            if (it != adj.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                stk.push_back(v);
            } else {
                path.push_back(u);
                stk.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};