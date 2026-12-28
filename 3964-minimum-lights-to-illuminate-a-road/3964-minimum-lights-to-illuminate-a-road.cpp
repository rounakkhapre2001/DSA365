class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<pair<int, int>> intervals;
        intervals.reserve(n);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                intervals.push_back({l, r});
            }
        }

        sort(intervals.begin(), intervals.end());

        int added = 0;
        int idx = 0;
        int m = static_cast<int>(intervals.size());
        int coveredEnd = -1;
        int pos = 0;

        while (pos < n) {
            while (idx < m && intervals[idx].first <= pos) {
                coveredEnd = max(coveredEnd, intervals[idx].second);
                ++idx;
            }

            if (pos <= coveredEnd) {
                pos = coveredEnd + 1;
                continue;
            }

            // Install an additional bulb as far right as possible while still covering `pos`.
            int bulbPos = min(n - 1, pos + 1);
            ++added;
            pos = min(n, bulbPos + 2);
        }

        return added;
    }
};