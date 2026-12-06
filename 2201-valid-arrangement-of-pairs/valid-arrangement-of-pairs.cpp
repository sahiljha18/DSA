
class Solution {
public:

    unordered_map<int, vector<int>> adj;
    vector<vector<int>> ans;

    void dfs(int node) {

        while(!adj[node].empty()) {

            int next = adj[node].back();

            adj[node].pop_back();

            dfs(next);
        }

        ans.push_back({node});
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int,int> indegree, outdegree;

        // Build graph
        for(auto it : pairs) {

            int u = it[0];
            int v = it[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        int start = pairs[0][0];

        // Find starting node
        for(auto it : pairs) {

            int u = it[0];

            if(outdegree[u] - indegree[u] == 1) {
                start = u;
                break;
            }
        }

        // DFS
        dfs(start);

        // Reverse the path
        reverse(ans.begin(), ans.end());

        // Convert node path into pairs
        vector<vector<int>> result;

        for(int i = 0; i + 1 < ans.size(); i++) {

            result.push_back({
                ans[i][0],
                ans[i+1][0]
            });
        }

        return result;
    }
};
