#include <iostream>
#include <list>
#include <vector>
#include <stack>
using namespace std;

class Graph
{
    int numVertices;
    list<int> *adjList;

    // Topological sort helper
    void topoDFS(int curr, vector<bool> &vis, stack<int> &s)
    {
        vis[curr] = true;

        list<int>::iterator it;
        for (it = adjList[curr].begin(); it != adjList[curr].end(); ++it)
        {
            int v = *it;
            if (!vis[v])
            {
                topoDFS(v, vis, s);
            }
        }

        s.push(curr); // push after all descendants are done
    }

public:
    Graph(int vertices)
    {
        numVertices = vertices;
        adjList = new list<int>[vertices];
    }

    void addEdge(int src, int dest)
    {
        adjList[src].push_back(dest); // directed: only src -> dest
    }

    void topoSort()
    {
        vector<bool> vis(numVertices, false);
        stack<int> s;

        for (int i = 0; i < numVertices; i++)
        {
            if (!vis[i])
            {
                topoDFS(i, vis, s);
            }
        }

        cout << "Topological order: ";
        while (!s.empty())
        {
            cout << s.top() << " ";
            s.pop();
        }
        cout << endl;
    }
};

int main()
{
    Graph g(6);
    g.addEdge(5, 0);
    g.addEdge(5, 2);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);

    g.topoSort();
    return 0;
}