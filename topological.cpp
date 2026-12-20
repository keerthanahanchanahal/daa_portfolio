#include <iostream>
#include <vector>
#include <stack>
using namespace std;

void DFS(int vertex, vector<vector<int>>& adj,
         vector<bool>& visited, stack<int>& result) {

    visited[vertex] = true;

    for (int neighbour : adj[vertex]) {
        if (!visited[neighbour]) {
            DFS(neighbour, adj, visited, result);
        }
    }

    result.push(vertex);
}

void topologicalSort(int vertices, vector<vector<int>>& adj) {
    vector<bool> visited(vertices, false);
    stack<int> result;

    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            DFS(i, adj, visited, result);
        }
    }

    cout << "\nTopological Sorting:\n";

    while (!result.empty()) {
        cout << result.top() << " ";
        result.pop();
    }

    cout << endl;
}

int main() {
    int vertices, edges;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    vector<vector<int>> adj(vertices);

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (source destination):\n";

    for (int i = 0; i < edges; i++) {
        int source, destination;
        cin >> source >> destination;
        adj[source].push_back(destination);
    }

    topologicalSort(vertices, adj);

    return 0;
}