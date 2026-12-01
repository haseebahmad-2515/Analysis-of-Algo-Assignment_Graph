#include <iostream>
#include <vector>
#include <list>
#include <queue>
using namespace std;

class Graph
{
    int numVertices;
    list<int> *adjList;
    // DFS Traversal

    void dfsHelper(int src, vector<bool> &vis)
    {
        cout << src << " ";
        vis[src] = true;

        list<int>::iterator it;
        for (it = adjList[src].begin(); it != adjList[src].end(); ++it)
        {
            int dest = *it;
            if (!vis[dest])
            {
                dfsHelper(dest, vis);
            }
        }
    }

public:
    Graph(int vertices)
    {
        numVertices = vertices;
        adjList = new list<int>[vertices];
    }
    void addEdge(int src, int dest)
    {
        adjList[src].push_back(dest);
        adjList[dest].push_back(src);
    }

    void BFS(int start)
    {
        bool *visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++)
            visited[i] = false;

        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            cout << v << " ";
            for (int neighbor : adjList[v])
            {
                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
        delete[] visited;
    }
    void dfs()
    {
        int start = 0;
        vector<bool> vis(numVertices, false);

        dfsHelper(start, vis);
        cout << endl;
    }
};
int main()
{
    Graph g(5);
    g.addEdge(0, 1);
    g.addEdge(0, 4);
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 3);
    g.addEdge(3, 4);

    cout << "BFS: ";
    g.BFS(0);

    cout << "DFS: ";
    g.dfs();
    return 0;
}