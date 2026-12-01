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

    void addEdge(int src, int dest)
    {
        adjList[src].push_back(dest); // undirected: store both directions
        adjList[dest].push_back(src);
    }

    void readAdjList()
    {
        int x;
        cout << "Enter neighbors of each vertex (-1 to stop, enter each edge once):" << endl;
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

    // Degree of an undirected vertex = number of edges touching it
    void printDegrees()
    {
        for (int v = 0; v < numVertices; v++)
        {
            cout << "Vertex " << v << ": degree = " << adjList[v].size() << endl;
        }
    }
    // Complete undirected graph: every pair of distinct vertices is connected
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
    ~Graph()
    {
        delete[] adjList;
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
        cout << "Complete undirected graph" << endl;
    }
    else
    {
        cout << "Not a complete undirected graph" << endl;
    }
    return 0;
}