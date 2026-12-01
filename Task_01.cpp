#include <iostream>
#include <vector>
#include <list>
using namespace std;

class Graph
{
    int numVertices;
    int numEdges;
    list<int> *adjList;
    vector<vector<int>> matrix;
    vector<vector<int>> incMatrix;

public:
    Graph(int vertices)
    {
        numVertices = vertices;
        numEdges = 0;
        adjList = new list<int>[vertices];
        matrix.resize(vertices, vector<int>(vertices, 0));
        incMatrix.resize(vertices);
    }

    void addEdge(int src, int dest)
    {
        adjList[src].push_back(dest);
        matrix[src][dest] = 1;

        for (int i = 0; i < numVertices; i++)
        {
            incMatrix[i].push_back(0);
        }
        incMatrix[src][numEdges] = -1; // source
        incMatrix[dest][numEdges] = 1; // destination
        numEdges++;
    }

    // Input 1: adjacency list
    void readAdjList()
    {
        int x;
        for (int i = 0; i < numVertices; i++)
        {
            cout << "Enter neighbors of vertex " << i << " (-1 to stop): ";
            cin >> x;
            while (x != -1)
            {
                addEdge(i, x);
                cin >> x;
            }
        }
    }

    // Input 2: adjacency matrix
    void readAdjMatrix()
    {
        int val;
        cout << "Enter the adjacency matrix row by row:" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
            {
                cin >> val;
                if (val == 1)
                {
                    addEdge(i, j);
                }
            }
        }
    }

    // Input 3: incidence matrix (-1 = source, +1 = destination)
    void readIncidence()
    {
        int E;
        cout << "Enter the number of edges: ";
        cin >> E;

        vector<vector<int>> inc(numVertices, vector<int>(E, 0));
        cout << "Enter the incidence matrix row by row:" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < E; j++)
            {
                cin >> inc[i][j];
            }
        }

        for (int j = 0; j < E; j++)
        {
            int src = -1, dest = -1;
            for (int i = 0; i < numVertices; i++)
            {
                if (inc[i][j] == -1)
                    src = i;
                if (inc[i][j] == 1)
                    dest = i;
            }
            addEdge(src, dest);
        }
    }

    void printAdjList()
    {
        cout << "\nAdjacency list:" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            cout << i << ": ";
            for (int dest : adjList[i])
            {
                cout << dest << " ";
            }
            cout << endl;
        }
    }

    void printMatrix()
    {
        cout << "\nAdjacency matrix:" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
            {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    void printIncidence()
    {
        cout << "\nIncidence matrix:" << endl;
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numEdges; j++)
            {
                cout << incMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
    ~Graph()
    {
        delete[] adjList;
    }
};

int main()
{
    int n, choice;
    cout << "Enter the number of vertices: ";
    cin >> n;

    cout << "Choose the input representation:" << endl;
    cout << "1. Adjacency list" << endl;
    cout << "2. Adjacency matrix" << endl;
    cout << "3. Incidence matrix" << endl;
    cout << "Choice: ";
    cin >> choice;

    Graph g(n);

    if (choice == 1)
    {
        g.readAdjList();
    }
    else if (choice == 2)
    {
        g.readAdjMatrix();
    }
    else if (choice == 3)
    {
        g.readIncidence();
    }
    else
    {
        cout << "Invalid choice" << endl;
        return 0;
    }

    // Convert to the other representations and print all three
    g.printAdjList();
    g.printMatrix();
    g.printIncidence();
    return 0;
}