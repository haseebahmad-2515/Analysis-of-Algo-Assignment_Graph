#include<iostream>
#include<list>
using namespace std;

class Graph {
    int numVertices;
    list<int> *adjList;

public:
    Graph(int vertices){
        numVertices = vertices;
        adjList = new list<int>[vertices];
    }


    void addEdge(int src, int dest){
        adjList[src].push_back(dest);   
    }
    void readAdjList(){
        int x;
        cout << "Enter neighbors of each vertex (-1 to stop):" << endl;
        for(int i = 0; i < numVertices; i++){
            cout << "Vertex " << i << ": ";
            cin >> x;
            while(x != -1){
                addEdge(i, x);
                cin >> x;
            }
        }
    }

    // Returns the transpose: for every edge u -> v, add v -> u
    Graph transpose(){
        Graph t(numVertices);
        for(int u = 0; u < numVertices; u++){
            for(int v : adjList[u]){
                t.addEdge(v, u);
            }
        }
        return t;
    }

    void printAdjList(){
        for(int i = 0; i < numVertices; i++){
            cout << i << ": ";
            for(int x : adjList[i]){
                cout << x << " ";
            }
            cout << endl;
        }
    }
    
    ~Graph(){
        delete[] adjList;
    }
};

int main(){
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    Graph g(n);
    g.readAdjList();

    Graph t = g.transpose();

    cout << "\nAdjacency list:" << endl;
    g.printAdjList();

    cout << "\nTranspose (adjacency list):" << endl;
    t.printAdjList();
    return 0;
}