class Solution {
    struct DSU {
        vector<int> parent, sz;
        DSU(int n) : parent(n), sz(n, 1) {
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int x) {
            if (parent[x] == x) return x;
            return parent[x] = find(parent[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
        }
    };

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int ru = dsu.find(req[0]);
            int rv = dsu.find(req[1]);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool ok = true;
            for (const auto& res : restrictions) {
                int rx = dsu.find(res[0]);
                int ry = dsu.find(res[1]);
                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                dsu.unite(ru, rv);
            }
            ans.push_back(ok);
        }

        return ans;
    }
};