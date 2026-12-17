class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }

        vector<int> left(n, 1);
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            if (1LL * nums[i] - nums[i - 1] == 1LL * nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        vector<int> right(n, 1);
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (1LL * nums[i + 1] - nums[i] == 1LL * nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, left[i], right[i]});
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, right[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n) {
                long long span = 1LL * nums[i + 1] - nums[i - 1];
                if (span % 2 == 0) {
                    long long d = span / 2;
                    int leftPart = (i == 1 || (1LL * nums[i - 1] - nums[i - 2] == d)) ? left[i - 1] : 1;
                    int rightPart = (i + 2 == n || (1LL * nums[i + 2] - nums[i + 1] == d)) ? right[i + 1] : 1;
                    ans = max(ans, leftPart + 1 + rightPart);
                }
            }
        }

        return ans;
    }
};