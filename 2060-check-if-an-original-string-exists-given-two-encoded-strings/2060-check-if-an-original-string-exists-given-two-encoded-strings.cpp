class Solution {
    static constexpr int OFFSET = 1000;
    int n1, n2;
    string s1, s2;
    // memo[i][j][diff + OFFSET]: 0 = unvisited, 1 = false, 2 = true
    vector<vector<vector<uint8_t>>> memo;

    vector<pair<int, int>> getNumbers(const string& s, int idx) const {
        vector<pair<int, int>> res;
        long long val = 0;
        for (int k = idx; k < static_cast<int>(s.size()) && k < idx + 3; ++k) {
            if (!isdigit(static_cast<unsigned char>(s[k]))) {
                break;
            }
            val = val * 10 + (s[k] - '0');
            res.push_back({static_cast<int>(val), k + 1});
        }
        return res;
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        int dIdx = diff + OFFSET;
        if (dIdx < 0 || dIdx >= 2 * OFFSET + 1) {
            return false;
        }
        if (memo[i][j][dIdx] != 0) {
            return memo[i][j][dIdx] == 2;
        }

        bool ok = false;

        if (diff > 0) {
            if (j < n2) {
                if (isdigit(static_cast<unsigned char>(s2[j]))) {
                    for (auto [val, nextJ] : getNumbers(s2, j)) {
                        if (dfs(i, nextJ, diff - val)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = dfs(i, j + 1, diff - 1);
                }
            }
        } else if (diff < 0) {
            if (i < n1) {
                if (isdigit(static_cast<unsigned char>(s1[i]))) {
                    for (auto [val, nextI] : getNumbers(s1, i)) {
                        if (dfs(nextI, j, diff + val)) {
                            ok = true;
                            break;
                        }
                    }
                } else {
                    ok = dfs(i + 1, j, diff + 1);
                }
            }
        } else {
            if (i < n1 && j < n2 &&
                !isdigit(static_cast<unsigned char>(s1[i])) &&
                !isdigit(static_cast<unsigned char>(s2[j]))) {
                if (s1[i] == s2[j]) {
                    ok = dfs(i + 1, j + 1, 0);
                }
            } else {
                if (i < n1 && isdigit(static_cast<unsigned char>(s1[i]))) {
                    for (auto [val, nextI] : getNumbers(s1, i)) {
                        if (dfs(nextI, j, val)) {
                            ok = true;
                            break;
                        }
                    }
                }
                if (!ok && j < n2 && isdigit(static_cast<unsigned char>(s2[j]))) {
                    for (auto [val, nextJ] : getNumbers(s2, j)) {
                        if (dfs(i, nextJ, -val)) {
                            ok = true;
                            break;
                        }
                    }
                }
            }
        }

        memo[i][j][dIdx] = ok ? 2 : 1;
        return ok;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        this->s1 = std::move(s1);
        this->s2 = std::move(s2);
        n1 = static_cast<int>(this->s1.size());
        n2 = static_cast<int>(this->s2.size());
        memo.assign(n1 + 1, vector<vector<uint8_t>>(n2 + 1, vector<uint8_t>(2 * OFFSET + 1, 0)));
        return dfs(0, 0, 0);
    }
};