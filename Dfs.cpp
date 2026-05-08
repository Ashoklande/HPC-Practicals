#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>

using namespace std;

const int MAX = 100000;

vector<int> graph[MAX];
bool visited[MAX];

void dfs(int node) {

    stack<int> s;

    s.push(node);

    cout << "\nDFS Traversal: ";

    while (!s.empty()) {

        int curr_node = s.top();
        s.pop();

        if (!visited[curr_node]) {

            visited[curr_node] = true;

            cout << curr_node << " ";

            #pragma omp parallel for
            for (int i = 0; i < graph[curr_node].size(); i++) {

                int adj_node = graph[curr_node][i];

                if (!visited[adj_node]) {

                    s.push(adj_node);
                }
            }
        }
    }
}

int main() {

    int n, m, start_node;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> m;

    cout << "Enter starting node for DFS: ";
    cin >> start_node;

    cout << "\nEnter edges (u v format):\n";
    cout << "Example: 0 1\n";
    cout << "Means node 0 is connected to node 1\n\n";

    for (int i = 0; i < m; i++) {

        int u, v;

        cout << "Enter edge " << i + 1 << ": ";
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {

        visited[i] = false;
    }

    dfs(start_node);

    return 0;
}
