#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
bool cycle = false;

void BFS(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int x : adj[node]) {
            if (!visited[x]) {
                visited[x] = true;
                q.push(x);
            }
        }
    }
}

// DFS with cycle detection
void DFS(int node, int parent, bool show = true) {
    visited[node] = true;

    if (show)
        cout << node << " ";

    for (int x : adj[node]) {
        if (!visited[x])
            DFS(x, node, show);
        else if (x != parent)
            cycle = true;
    }
}

int main() {
    int n, e, u, v, start;

    cout << "Enter vertices and edges: ";
    cin >> n >> e;

    adj.resize(n);

    cout << "Enter edges:\n";

    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "\nAdjacency List:\n";

    for (int i = 0; i < n; i++) {
        cout << i << " -> ";

        for (int x : adj[i])
            cout << x << " ";

        cout << endl;
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    visited.assign(n, false);
    cout << "BFS: ";
    BFS(start);

    visited.assign(n, false);
    cout << "\nDFS: ";
    DFS(start, -1);

    // Check disconnected components for cycles
    for (int i = 0; i < n; i++) {
        if (!visited[i])
            DFS(i, -1, false);
    }

    if (cycle)
        cout << "\nCycle Detected in Graph";
    else
        cout << "\nNo Cycle Found in Graph";

    return 0;
}