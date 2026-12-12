class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long max1 = LLONG_MIN, max2 = LLONG_MIN;
        long long min1 = LLONG_MAX, min2 = LLONG_MAX;

        for (int x : nums) {
            long long val = x;
            if (val >= max1) {
                max2 = max1;
                max1 = val;
            } else if (val > max2) {
                max2 = val;
            }

            if (val <= min1) {
                min2 = min1;
                min1 = val;
            } else if (val < min2) {
                min2 = val;
            }
        }

        long long bestPairAbs = max({
            llabs(max1 * max2),
            llabs(min1 * min2),
            llabs(max1 * min1)
        });

        return bestPairAbs * 100000LL;
    }
};