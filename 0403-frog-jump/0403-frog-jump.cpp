class Solution {
    unordered_map<int, int> posToIdx;
    unordered_set<long long> failed;
    int n;

    bool dfs(const vector<int>& stones, int idx, int k) {
        if (idx == n - 1) {
            return true;
        }

        long long key = (static_cast<long long>(idx) << 32) | static_cast<unsigned int>(k);
        if (failed.count(key)) {
            return false;
        }

        for (int jump = k - 1; jump <= k + 1; ++jump) {
            if (jump <= 0) {
                continue;
            }
            long long nextPos = static_cast<long long>(stones[idx]) + jump;
            if (nextPos > INT_MAX) {
                continue;
            }
            auto it = posToIdx.find(static_cast<int>(nextPos));
            if (it != posToIdx.end() && dfs(stones, it->second, jump)) {
                return true;
            }
        }

        failed.insert(key);
        return false;
    }

public:
    bool canCross(vector<int>& stones) {
        n = static_cast<int>(stones.size());
        if (n <= 1) {
            return true;
        }
        if (stones[1] != 1) {
            return false;
        }

        posToIdx.reserve(n * 2);
        for (int i = 0; i < n; ++i) {
            posToIdx[stones[i]] = i;
        }

        return dfs(stones, 1, 1);
    }
};