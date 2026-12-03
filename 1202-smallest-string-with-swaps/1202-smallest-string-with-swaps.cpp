#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootX] = rootY;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        // 1. Connect all swappable index pairs into components
        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // 2. Group indices by their root component
        vector<vector<int>> components(n);
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(i);
        }

        // 3. Sort characters within each connected component and place them back
        for (const auto& indices : components) {
            if (indices.empty()) continue;

            string chars;
            chars.reserve(indices.size());
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }

            sort(chars.begin(), chars.end());

            for (size_t i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};
