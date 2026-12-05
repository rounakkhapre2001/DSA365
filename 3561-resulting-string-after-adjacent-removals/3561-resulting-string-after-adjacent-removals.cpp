class Solution {
    bool areConsecutive(char a, char b) const {
        int diff = abs(static_cast<int>(a) - static_cast<int>(b));
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(string s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty() && areConsecutive(res.back(), c)) {
                res.pop_back();
            } else {
                res.push_back(c);
            }
        }

        return res;
    }
};