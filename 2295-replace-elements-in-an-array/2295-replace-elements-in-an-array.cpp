class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = static_cast<int>(nums.size());
        unordered_map<int, int> valToIdx;
        valToIdx.reserve(n * 2);

        for (int i = 0; i < n; ++i) {
            valToIdx[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            int idx = valToIdx[oldVal];
            valToIdx.erase(oldVal);
            valToIdx[newVal] = idx;
            nums[idx] = newVal;
        }

        return nums;
    }
};