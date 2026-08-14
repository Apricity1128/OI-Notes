#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Edge {
    int destination;
    int weight;
};

// Dijkstra's Algorithm
vector<int> dijkstra(int start, const vector<vector<Edge>>& graph, int n) {
    vector<int> dist(n + 1, INT_MAX); // Distances to nodes
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; // Min-heap
    pq.push({0, start});
    dist[start] = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (const Edge& edge : graph[u]) {
            int v = edge.destination;
            int weight = edge.weight;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        vector<string> portals(n + 1);
        vector<vector<Edge>> graph(n + 1);
        unordered_map<string, unordered_set<int>> color_map;

        // Read portal colors
        for (int i = 1; i <= n; ++i) {
            cin >> portals[i];
            color_map[portals[i]].insert(i);
        }

        // Build the graph based on portals' colors
        for (auto& [color, cities] : color_map) {
            vector<int> city_list(cities.begin(), cities.end());
            for (int i = 0; i < city_list.size(); ++i) {
                for (int j = i + 1; j < city_list.size(); ++j) {
                    int u = city_list[i];
                    int v = city_list[j];
                    int weight = abs(u - v);
                    graph[u].push_back({v, weight});
                    graph[v].push_back({u, weight});
                }
            }
        }

        // Process queries
        while (q--) {
            int x, y;
            cin >> x >> y;

            if (x == y) {
                cout << 0 << '\n';
                continue;
            }

            vector<int> dist = dijkstra(x, graph, n);
            cout << (dist[y] == INT_MAX ? -1 : dist[y]) << '\n';
        }
    }

    return 0;
}

