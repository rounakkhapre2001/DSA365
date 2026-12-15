class Solution {
public:
    string toHex(int num) {
        if (num == 0) {
            return "0";
        }

        const string hexChars = "0123456789abcdef";
        uint32_t u = static_cast<uint32_t>(num);
        string ans;

        while (u > 0) {
            ans.push_back(hexChars[u & 0xf]);
            u >>= 4;
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};