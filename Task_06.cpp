#include<iostream>
#include<vector>
#include<list>
#include<stack>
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

    void dfsHelper(int u, vector<bool> &vis, stack<int> &s){
        vis[u] = true;
        for(int v : adjList[u]){
            if(!vis[v]){
                dfsHelper(v, vis, s);
            }
        }
        s.push(u);
    }

    void printSCCs(){
        
        vector<bool> vis(numVertices, false);
        stack<int> order;
        for(int i = 0; i < numVertices; i++){
            if(!vis[i]){
                dfsHelper(i, vis, order);
            }
        }

        // Transpose
        Graph t = transpose();

        // Pass 2: take vertices in reverse finish order, DFS on the transpose
        vector<bool> vis2(numVertices, false);
        int count = 0;
        while(!order.empty()){
            int v = order.top();
            order.pop();
            if(!vis2[v]){
                stack<int> comp;
                t.dfsHelper(v, vis2, comp);

                count++;
                cout << "SCC " << count << ": ";
                while(!comp.empty()){
                    cout << comp.top() << " ";
                    comp.pop();
                }
                cout << endl;
            }
        }
    }
};

int main(){
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    Graph g(n);
    g.readAdjList();

    g.printSCCs();
    return 0;
}