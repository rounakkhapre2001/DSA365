class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        vector<int> endLen(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                endLen[i] = endLen[i - 1] + 1;
            }
        }

        vector<int> startLen(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                startLen[i] = startLen[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, endLen[i]);
            if (i > 0) {
                ans = max(ans, endLen[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, startLen[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, endLen[i - 1] + 1 + startLen[i + 1]);
            }
        }

        return ans;
    }
};