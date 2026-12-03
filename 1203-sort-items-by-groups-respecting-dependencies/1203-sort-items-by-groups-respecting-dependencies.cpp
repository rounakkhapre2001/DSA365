class Solution {
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int>& indeg) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (indeg[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indeg[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {};
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        int totalGroups = nextGroupId;
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndeg(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            int gCurr = group[curr];
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                ++itemIndeg[curr];

                int gPrev = group[prev];
                if (gPrev != gCurr) {
                    groupAdj[gPrev].push_back(gCurr);
                    ++groupIndeg[gCurr];
                }
            }
        }

        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupIndeg);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndeg);
        if (static_cast<int>(itemOrder.size()) != n) {
            return {};
        }

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};