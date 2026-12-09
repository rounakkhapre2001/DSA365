class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        if (m > n) {
            return false;
        }

        bool canMap[128][128] = {};
        for (int c = 0; c < 128; ++c) {
            canMap[c][c] = true;
        }
        for (const auto& pair : mappings) {
            canMap[static_cast<unsigned char>(pair[0])][static_cast<unsigned char>(pair[1])] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char from = static_cast<unsigned char>(sub[j]);
                unsigned char to = static_cast<unsigned char>(s[i + j]);
                if (!canMap[from][to]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};