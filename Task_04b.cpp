#include<iostream>
#include<vector>
using namespace std;

class Graph {
    int numVertices;
    vector<vector<int>> matrix;

public:
    Graph(int vertices){
        numVertices = vertices;
        matrix.resize(vertices, vector<int>(vertices, 0));
    }

    void addEdge(int src, int dest){
        matrix[src][dest] = 1;   
    }

    void readAdjMatrix(){
        int val;
        cout << "Enter the adjacency matrix row by row:" << endl;
        for(int i = 0; i < numVertices; i++){
            for(int j = 0; j < numVertices; j++){
                cin >> val;
                if(val == 1){
                    addEdge(i, j);
                }
            }
        }
    }

    // Returns the transpose: for every edge u -> v, add v -> u
    Graph transpose(){
        Graph t(numVertices);
        for(int u = 0; u < numVertices; u++){
            for(int v = 0; v < numVertices; v++){
                if(matrix[u][v] == 1){
                    t.addEdge(v, u);
                }
            }
        }
        return t;
    }

    void printMatrix(){
        for(int i = 0; i < numVertices; i++){
            for(int j = 0; j < numVertices; j++){
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main(){
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;

    Graph g(n);
    g.readAdjMatrix();

    Graph t = g.transpose();

    cout << "\nAdjacency matrix:" << endl;
    g.printMatrix();

    cout << "\nTranspose (adjacency matrix):" << endl;
    t.printMatrix();
    return 0;
}