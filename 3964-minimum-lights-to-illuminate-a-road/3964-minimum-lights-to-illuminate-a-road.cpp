#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Step 1: Mark ranges covered by existing working bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left] += 1;
                diff[right + 1] -= 1;
            }
        }

        // Step 2: Sweep left-to-right and greedily place new bulbs
        int additionalBulbs = 0;
        int currentCoverage = 0;
        int coveredUntil = -1;

        for (int i = 0; i < n; ++i) {
            currentCoverage += diff[i];

            // Position i is already lit by an existing bulb or a newly placed bulb
            if (currentCoverage > 0 || i <= coveredUntil) {
                continue;
            }

            // Position i is unlit: place a new bulb at i + 1 to cover [i, i + 1, i + 2]
            additionalBulbs++;
            coveredUntil = i + 2;
        }

        return additionalBulbs;
    }
};
