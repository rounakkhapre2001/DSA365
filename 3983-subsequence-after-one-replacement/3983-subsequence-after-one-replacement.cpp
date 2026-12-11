class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = static_cast<int>(s.size());
        int n = static_cast<int>(t.size());
        if (m > n) {
            return false;
        }

        vector<int> pref(m + 1, n + 1);
        pref[0] = 0;
        for (int i = 1; i <= m; ++i) {
            int ptr = pref[i - 1];
            while (ptr < n && t[ptr] != s[i - 1]) {
                ++ptr;
            }
            if (ptr < n) {
                pref[i] = ptr + 1;
            } else {
                break;
            }
        }

        if (pref[m] <= n) {
            return true;
        }

        vector<int> suff(m + 1, -1);
        suff[m] = n - 1;
        for (int i = m - 1; i >= 0; --i) {
            int ptr = suff[i + 1];
            while (ptr >= 0 && t[ptr] != s[i]) {
                --ptr;
            }
            if (ptr >= 0) {
                suff[i] = ptr - 1;
            } else {
                break;
            }
        }

        for (int k = 0; k < m; ++k) {
            if (pref[k] <= n && suff[k + 1] >= 0 && pref[k] <= suff[k + 1]) {
                return true;
            }
        }

        return false;
    }
};