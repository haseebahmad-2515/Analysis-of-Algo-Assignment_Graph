#include<iostream>
#include<vector>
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

    ~Graph(){
        delete[] adjList;
    }

    void addEdge(int src, int dest){
        adjList[src].push_back(dest);   // undirected: store both directions
        adjList[dest].push_back(src);
    }

    void readAdjList(){
        int x;
        cout << "Enter neighbors of each vertex (-1 to stop, enter each edge once):" << endl;
        for(int i = 0; i < numVertices; i++){
            cout << "Vertex " << i << ": ";
            cin >> x;
            while(x != -1){
                addEdge(i, x);
                cin >> x;
            }
        }
    }

    // DFS that collects every vertex reachable from u into comp
    void dfsHelper(int u, vector<bool> &vis, vector<int> &comp){
        vis[u] = true;
        comp.push_back(u);
        for(int v : adjList[u]){
            if(!vis[v]){
                dfsHelper(v, vis, comp);
            }
        }
    }

    void printComponents(){
        vector<bool> vis(numVertices, false);
        int count = 0;

        for(int i = 0; i < numVertices; i++){
            if(!vis[i]){
                vector<int> comp;
                dfsHelper(i, vis, comp);
                count++;

                cout << "Component " << count << ": ";
                for(int x : comp){
                    cout << x << " ";
                }
                cout << endl;
            }
        }
        cout << "Total connected components: " << count << endl;
    }
};

int main(){
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    Graph g(n);
    g.readAdjList();

    g.printComponents();
    return 0;
}