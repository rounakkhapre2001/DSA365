class Solution {
public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        sort(people.begin(), people.end(), [](const vector<int>& a, const vector<int>& b) {
            if (a[0] != b[0]) {
                return a[0] > b[0];
            }
            return a[1] < b[1];
        });

        vector<vector<int>> ans;
        ans.reserve(people.size());
        for (const auto& person : people) {
            ans.insert(ans.begin() + person[1], person);
        }

        return ans;
    }
};