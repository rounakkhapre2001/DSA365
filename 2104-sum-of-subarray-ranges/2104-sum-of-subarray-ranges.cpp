class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        vector<int> prevGreater(n, -1), nextGreater(n, n);
        vector<int> prevSmaller(n, -1), nextSmaller(n, n);
        vector<int> stk;
        stk.reserve(n);

        // Previous strictly greater & next greater-or-equal
        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && nums[stk.back()] < nums[i]) {
                nextGreater[stk.back()] = i;
                stk.pop_back();
            }
            prevGreater[i] = stk.empty() ? -1 : stk.back();
            stk.push_back(i);
        }

        stk.clear();

        // Previous strictly smaller & next smaller-or-equal
        for (int i = 0; i < n; ++i) {
            while (!stk.empty() && nums[stk.back()] > nums[i]) {
                nextSmaller[stk.back()] = i;
                stk.pop_back();
            }
            prevSmaller[i] = stk.empty() ? -1 : stk.back();
            stk.push_back(i);
        }

        long long sumMax = 0, sumMin = 0;
        for (int i = 0; i < n; ++i) {
            long long maxCount = 1LL * (i - prevGreater[i]) * (nextGreater[i] - i);
            long long minCount = 1LL * (i - prevSmaller[i]) * (nextSmaller[i] - i);
            sumMax += nums[i] * maxCount;
            sumMin += nums[i] * minCount;
        }

        return sumMax - sumMin;
    }
};