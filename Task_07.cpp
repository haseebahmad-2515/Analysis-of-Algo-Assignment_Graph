#include <iostream>
#include <vector>
#include <list>
using namespace std;

class Graph
{
    int numVertices;
    list<int> *adjList;

public:
    Graph(int vertices)
    {
        numVertices = vertices;
        adjList = new list<int>[vertices];
    }

    ~Graph()
    {
        delete[] adjList;
    }

    void addEdge(int src, int dest)
    {
        adjList[src].push_back(dest); // directed: only src -> dest
    }

    void readAdjList()
    {
        int x;
        cout << "Enter neighbors of each vertex (-1 to stop):" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            cout << "Vertex " << i << ": ";
            cin >> x;
            while (x != -1)
            {
                addEdge(i, x);
                cin >> x;
            }
        }
    }

    // Out-degree = number of edges leaving v (size of its list)
    // In-degree = number of edges entering v (times v appears in any list)
    void printDegrees()
    {
        for (int v = 0; v < numVertices; v++)
        {
            int inDeg = 0;
            for (int u = 0; u < numVertices; u++)
            {
                for (int x : adjList[u])
                {
                    if (x == v)
                    {
                        inDeg++;
                    }
                }
            }
            int outDeg = adjList[v].size();

            cout << "Vertex " << v << ": in-degree = " << inDeg
                 << ", out-degree = " << outDeg << endl;
        }
    }

    // Complete directed graph: every vertex has an edge to every other vertex
    bool isComplete()
    {
        for (int i = 0; i < numVertices; i++)
        {
            vector<bool> visited(numVertices, false);

            for (int x : adjList[i])
            {
                visited[x] = true;
            }

            for (int j = 0; j < numVertices; j++)
            {
                if (i != j && visited[j] == false)
                {
                    return false;
                }
            }
        }

        return true;
    }
};

int main()
{
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    Graph g(n);
    g.readAdjList();

    g.printDegrees();

    if (g.isComplete())
    {
        cout << "Complete directed graph" << endl;
    }
    else
    {
        cout << "Not a complete directed graph" << endl;
    }
    return 0;
}