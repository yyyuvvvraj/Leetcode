#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> in_deg, out_deg;

        // 1. Build adjacency list and compute in/out degrees
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            out_deg[u]++;
            in_deg[v]++;
        }

        // 2. Find the starting node for the Eulerian path
        int start_node = pairs[0][0];
        for (const auto& [node, out] : out_deg) {
            if (out - in_deg[node] == 1) {
                start_node = node;
                break;
            }
        }

        // 3. Hierholzer's algorithm (post-order DFS)
        vector<int> path;
        auto dfs = [&](auto& self, int u) -> void {
            while (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back(); // Remove edge as we traverse it
                self(self, v);
            }
            path.push_back(u);
        };

        dfs(dfs, start_node);

        // 4. Reverse path and construct result pairs
        reverse(path.begin(), path.end());
        vector<vector<int>> result;
        result.reserve(pairs.size());

        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};

//
// Created by Yuvraj Rajni Sachin Deshmukh on 06/12/26.
//
