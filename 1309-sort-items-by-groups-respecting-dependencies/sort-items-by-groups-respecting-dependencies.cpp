class Solution {
public:
    vector<int> topologicalSort(
        vector<vector<int>>& adj,
        vector<int>& indegree
    ) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> result;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            result.push_back(node);

            for (int neighbor : adj[node]) {
                indegree[neighbor]--;

                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        if (result.size() != adj.size()) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[i] == group[prev]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                } else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> sortedGroups =
            topologicalSort(groupGraph, groupIndegree);

        if (sortedGroups.empty()) {
            return {};
        }

        vector<int> sortedItems =
            topologicalSort(itemGraph, itemIndegree);

        if (sortedItems.empty()) {
            return {};
        }

        vector<vector<int>> itemsInGroup(m);

        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};
