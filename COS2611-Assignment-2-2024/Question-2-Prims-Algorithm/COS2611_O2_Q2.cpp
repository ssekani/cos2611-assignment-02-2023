#include <iostream>
#include <fstream>
#include <string>
#include<vector>
//Sekani Sakala - 15503526
//QUESTION: Can you generate C++ code that will implement Prim's algorithm using ADT with a time complexity of O(n^2)?
using namespace std;
class Graph
{
    int V;  // Number of vertices in the graph
    //CHANGE: An Integer representing weight is declared.
    int weight;
    vector<vector<int>> adjacencyMatrix;
public:
    //CHANGE: A new constructor is created, it sets V to 0.
    Graph() : V(0)
    {}
    //CHANGE: Change constructor to a void function which is called by
    //the function readFile().
    void graphSize(int vertices)
    {
        adjacencyMatrix.resize(V, vector<int>(V, 0));
    }
    //Function to add an edge between two vertices
    void addEdge(int src, int dest, int weight)
    {
        adjacencyMatrix[src][dest] = weight;
        adjacencyMatrix[dest][src] = weight;
    }
    //Function to find the vertex with the minimum key value
    int findMinKeyVertex(vector<int>& key, vector<bool>& mstSet)
    {
        int minKey = INT_MAX;
        int minIndex;
        for (int v = 0; v < V; v++)
        {
            if (!mstSet[v] && key[v] < minKey)
            {
                minKey = key[v];
                minIndex = v;
            }
        }
        return minIndex;
    }
    // Function to print the Minimum Spanning Tree
    void printMST(vector<int>& parent)
    {
        cout << "Minimum Spanning Tree using Prim's Algorithm:\n\n";
        for (int i = 1; i < V; i++)
        {
            cout << parent[i] << " - " << i << "\t" << endl;
        }
    }
    //Function to implement Prim's algorithm
    void primMST()
    {
        //Store the constructed MST
        vector<int> parent(V);
        //Key values used to pick minimum weight edge
        vector<int> key(V, INT_MAX);
        //To represent set of vertices not yet included in MST
        vector<bool> mstSet(V, false);
        //Start with the first vertex
        key[0] = 0;
        //First node is always the root of MST
        parent[0] = -1;
        for (int count = 0; count < V - 1; count++)
        {
            int u = findMinKeyVertex(key, mstSet);
            //Add the picked vertex to the MST set
            mstSet[u] = true;
            //Update key value and parent index of the adjacent vertices of the picked vertex
            for (int v = 0; v < V; v++)
            {
                if (adjacencyMatrix[u][v] && !mstSet[v] && adjacencyMatrix[u][v] < key[v])
                {
                    parent[v] = u;
                    key[v] = adjacencyMatrix[u][v];
                }
            }
        }
        //Print the Minimum Spanning Tree
        printMST(parent);
    }
    //CHANGE: Create a function that reads the file and calls the required functions.
    void readFile()
    {
        fstream file;
        file.open("C:\\data\\datatest2.txt", ios_base::in);
        if (!file)
        {
            cout << "File does not exist.";
        }
        else
        {
            int edge, vertex;
            file >> V;
            graphSize(V);
            //CHANGE:The number of edges is not required by the AI code.
            //Therefore it is ignored.
            file.ignore(2, ' ');
            while (1)
            {
                file >> vertex >> edge >> weight;
                addEdge(vertex, edge, weight);
                if (file.eof())
                break;
            }
        }
    }
};
int main()
{
    //CHANGE: All information is extracted from a file.
    //Therefore it is not declared in main().
    //CHANGE: Function calls and class declarations are made only.
    Graph g;
    g.readFile();
    g.primMST();
    return 0;
}
