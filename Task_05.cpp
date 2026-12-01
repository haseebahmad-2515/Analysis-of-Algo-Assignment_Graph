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

    void addEdge(int src, int dest){
        adjList[src].push_back(dest);   // directed: only src -> dest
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

    void dfsHelper(int u, vector<bool> &vis){
        vis[u] = true;
        for(int v : adjList[u]){
            if(!vis[v]){
                dfsHelper(v, vis);
            }
        }
    }

    // True if DFS from src visits every vertex
    bool reachesAll(int src){
        vector<bool> vis(numVertices, false);
        dfsHelper(src, vis);
        for(bool b : vis){
            if(!b) return false;
        }
        return true;
    }

    // Strongly connected: 0 reaches everyone, and everyone reaches 0 (checked on the transpose)
    bool isStronglyConnected(){
        if(!reachesAll(0)) return false;
        Graph t = transpose();
        return t.reachesAll(0);
    }

    // Weakly connected: ignore directions and check that 0 reaches everyone
    bool isWeaklyConnected(){
        Graph u(numVertices);
        for(int i = 0; i < numVertices; i++){
            for(int v : adjList[i]){
                u.addEdge(i, v);
                u.addEdge(v, i);
            }
        }
        return u.reachesAll(0);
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

    if(g.isStronglyConnected()){
        cout << "Strongly connected" << endl;
    }
    else if(g.isWeaklyConnected()){
        cout << "Weakly connected" << endl;
    }
    else{
        cout << "Not connected" << endl;
    }
    return 0;
}