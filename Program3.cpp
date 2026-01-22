/*
Author: Jeffrey Nance
Class-Section: CS315-001
Assignment: Programming Assignment 3
*/

//Class Notes Were Referred to.
//https://www.codingninjas.com/studio/library/implement-min-heap-in-c Was Used to Understand Priority Queue Code.
//https://www.geeksforgeeks.org/print-paths-given-source-destination-using-bfs/# Was Used to Figure Out Printing BFS/Dijkstra's.

#include <fstream>
#include <iostream>
#include <vector>
#include<map>
using namespace std;

//Ensure Minimum Heap Properties
void MinHeap(vector<int> &Q, int WeightLocation) {

    while (Q[WeightLocation / 2] > Q[WeightLocation]) {
        //Swap Parent of Weight With Weight
        int SaveWeight = Q[WeightLocation];
        Q[WeightLocation] = Q[WeightLocation / 2];
        Q[WeightLocation / 2] = SaveWeight;

        //Weight is Now Where Parent Was
        WeightLocation = WeightLocation / 2;
    }
}

//Ensure Minimum Heap Properties
void MinHeapify(vector<int> &Q, int SubRoot) {

    //Find Left/Right Children of SubRoot
    int LeftChild = 2 * SubRoot + 1;
    int RightChild = 2 * SubRoot + 2;

    //Assume SubRoot is Smallest
    int Smallest = SubRoot;

    //Check if LeftChild is Smallest
    if (LeftChild < Q.size() & Q[LeftChild] < Q[Smallest]) {
        Smallest = LeftChild;
    }

    //Check if RightChild is Smallest
    if (RightChild < Q.size() & Q[RightChild] < Q[Smallest]) {
        Smallest = RightChild;
    }

    //Check if Smallest is Not SubRoot
    if (Smallest != SubRoot){
        int SmallWeight = Q[Smallest];
        Q[Smallest] = Q[SubRoot];
        Q[SubRoot] = SmallWeight;
        MinHeapify(Q, Smallest);
    }
}

//Insert Into a Queue
void QInsert(vector<int> &Q, int Weight) {

    //Insert The Weight at The Bottom of The Queue
    int WeightLocation = Q.size();
    Q.push_back(Weight);

    //Ensure Minimum Heap Properties
    MinHeap(Q, WeightLocation);
}

//Extract The Minimum Value of a Queue
int QExtractMin(vector<int> &Q) {

    //Queue is Empty, Return -1 as Minimum
    if (Q.size() == 0) {
        return -1;
    }

    //Extract The Root of a Queue
    int Root = Q[0];
    Q[0] = Q[Q.size() - 1];
    Q.pop_back();

    //Ensure Minimum Heap Properties
    MinHeapify(Q, 0);

    return Root;
}

//Decrease The Value of a Key in a Queue
void QDecreaseKey(vector<int> &Q, int WeightLocation, int ReplaceValue) {

    if (ReplaceValue < Q[WeightLocation]) {
        //Replace Value of Weight at Weight's Location Within The Queue
        Q[WeightLocation] = ReplaceValue;

        //Ensure Minimum Heap Properties
        MinHeap(Q, WeightLocation);
    }
}

//Print a Path From Destination to Source
void PrintPath(map<string, string> Path, string Source, string Destination) {

    cout << "\nOverall Path From Destination to Source:\n";
    cout << Destination << " ";
    string path = Destination; //Start at Destination
    int pathlength = 1;

    //Path From Destination to Source
    while (path != Source) {
        cout << Path[path] << " ";
        path = Path[path];
        pathlength++;
    }
    cout << "\nPath Length: " << pathlength;
}

//Implement Breadth First Search For Shortest Path in a Graph
void BFS(map<string, vector<string> > AdjList, string Source, string Destination) {

    //Create List of Visited Vertices
    map<string, bool> visited;
    for (map<string, vector<string> >::iterator adj = AdjList.begin(); adj != AdjList.end(); adj++) {
        visited[adj -> first] = false;
    }

    //End of Queue
    vector<string> Q;
    Q.push_back(Source);
    int QEnd = Q.size();

    //Note How Many + Which Vertices Have Been Visited
    visited[Source] = true;
    map<string, string> BFSPath;
    int VisitedVertices = 1;
    int QTotal = 1;

    cout << "\n\n\nBreadth First Search: From " << Source << " to " << Destination << "\n";
    while (QEnd != 0) {
        //Dequeue Vertex
        string vertex = Q[0];
        Q.erase(Q.begin());
        QEnd--;

        //Print Shortest Path From Source to Destination
        if (vertex != Source) {QTotal++;}

        if (count(Q.begin(), Q.end(), Destination) == 0) {
            cout << vertex;
            if (QTotal % 5 != 0) {cout << ", ";}
            else {cout << "\n";}

            //Look at Vertex's Adjacent Vertices
            for (int adj = 0; adj < AdjList[vertex].size(); adj++) {
                //Apply Vertex's Adjacent Vertices to The Queue if Not Already Visited
                if (!visited[AdjList[vertex][adj]]) {
                    BFSPath[AdjList[vertex][adj]] = vertex;
                    visited[AdjList[vertex][adj]] = true;
                    VisitedVertices++;
                    Q.push_back(AdjList[vertex][adj]);
                    QEnd++;
                }
            }
        }

        else {
            //End Loop When Destination is Found
            cout << Destination;
            cout << "\n";
            VisitedVertices = VisitedVertices - Q.size();
            Q.empty();
            QEnd = 0;
        }
    }

    cout << VisitedVertices << " Vertices Visited.\n";
    PrintPath(BFSPath, Source, Destination);
}

//Implement Dijkstra's Algorithm For Shortest Path in a Graph
void DijkstraAlg(map<string, int> WeightedEdges, map<string, vector<string> > AdjList, string Source, string Destination) {

    //Create List of Visited Vertices + Remember Distance From Source to Each Vertex
    map<string, bool> visited; //Whether Vertex Has Been Visited
    map<string, int> Distance; //Shortest Distance Between Source + Vertex
    for (map<string, vector<string> >::iterator adj = AdjList.begin(); adj != AdjList.end(); adj++) {
        visited[adj -> first] = false;
        Distance[adj -> first] = 999999;
    }
    int VisitedVertices = 0;
    Distance[Source] = 0; //Distance to Source = 0

    //Initialize Q With Distance
    vector<int> Q;
    int QIndex; //Index of a Vertex Within The Queue
    int MinWeight; //Initialize MinWeight -> The Root of The Queue
    for (map<string, int>::iterator dist = Distance.begin(); dist != Distance.end(); dist++) {
        QInsert(Q, dist -> second);
    }

    //Current Vertex That Starts Adjacent Edges
    string MinVertex = Source;
    map<string, string> DAPath;

    cout << "\n\n\nDijkstra's Algorithm: From " << Source << " to " << Destination << "\n";
    while ((Q.size() != 0) & (MinVertex != Destination)) {

        //Report Distance to The MinVertex
        cout << "\nMinimum Distance to The Vertex " << MinVertex << ": " << Distance[MinVertex] << "\n";

        //Extract Information About MinVertex
        MinWeight = QExtractMin(Q);
        visited[MinVertex] = true;
        VisitedVertices++;

        //Loop Through All Adjacent Vertices
        for (vector<string>::iterator vertex = AdjList[MinVertex].begin(); vertex != AdjList[MinVertex].end(); vertex++) {
            if (Distance[*vertex] > Distance[MinVertex] + WeightedEdges[MinVertex + "," + *vertex]) {
                //Find Where The Adjacent Vertex is Within The Queue
                if (find(Q.begin(), Q.end(), Distance[*vertex]) - Q.begin() != -1) {
                    QIndex = find(Q.begin(), Q.end(), Distance[*vertex]) - Q.begin();
                }
                else {
                    QIndex = find(Q.begin(), Q.end(), 999999) - Q.begin();
                }

                cout << *vertex << " ";
                DAPath[*vertex] = MinVertex;
                Distance[*vertex] = Distance[MinVertex] + WeightedEdges[MinVertex + "," + *vertex];
                cout << Distance[*vertex] << " ";
                QDecreaseKey(Q, QIndex, Distance[*vertex]);
            }
        }
        cout << "\n";

        //Replace MinVertex With Q[0]'s Corresponding Vertex
        for (map<string, int>::iterator vertex = Distance.begin(); vertex != Distance.end(); vertex++) {
            if (vertex -> second == Q[0]) {MinVertex = vertex -> first; break;}
        }
    }

    //Report Distance to The Destination
    cout << "\nMinimum Distance to The Vertex " << MinVertex << ": " << Distance[MinVertex] << "\n";
    cout << "The Destination Vertex " << MinVertex << " Was Reached.\n";
    cout << VisitedVertices + 1 << " Vertices Visited.\n";
    PrintPath(DAPath, Source, Destination);
}

//Bonus: Prim's Algorithm For Minimum Spanning Tree in a Graph
void PrimAlg(map<string, int> WeightedEdges, map<string, vector<string> > AdjList, string Source) {

    //Create List of Visited Vertices + Remember Distance From Source to Each Vertex
    map<string, bool> visited; //Whether Vertex Has Been Visited
    map<string, int> Distance; //Shortest Distance Between Source + Vertex
    for (map<string, vector<string> >::iterator adj = AdjList.begin(); adj != AdjList.end(); adj++) {
        visited[adj -> first] = false;
        Distance[adj -> first] = 999999;
    }
    int VisitedVertices = 0;
    Distance[Source] = 0; //Distance to Source = 0

    //Initialize Q With Distance
    vector<int> Q;
    int QIndex; //Index of a Vertex Within The Queue
    int MinWeight; //Initialize MinWeight -> The Root of The Queue
    for (map<string, int>::iterator dist = Distance.begin(); dist != Distance.end(); dist++) {
        QInsert(Q, dist -> second);
    }

    //Current Vertex That Starts Adjacent Edges
    string MinVertex = Source;
    map<string, string> PrPath;

    cout << "\n\n\nPrim's Algorithm: From " << Source << "\n";
    while (Q.size() != 0) {

        //Report Distance to The MinVertex
        cout << "\nMinimum Distance to The Vertex " << MinVertex << ": " << Distance[MinVertex] << "\n";

        //Extract Information About MinVertex
        MinWeight = QExtractMin(Q);
        VisitedVertices++;
        visited[MinVertex] = true;

        //Loop Through All Adjacent Vertices
        for (vector<string>::iterator vertex = AdjList[MinVertex].begin(); vertex != AdjList[MinVertex].end(); vertex++) {

            if (PrPath.find(*vertex) == PrPath.end()) {
                PrPath[*vertex] = MinVertex;
            }

            if (!visited[*vertex] & (WeightedEdges[MinVertex + "," + *vertex] <= WeightedEdges[PrPath[*vertex] + "," + *vertex])) {
                //Find Where The Adjacent Vertex is Within The Queue
                if (find(Q.begin(), Q.end(), Distance[*vertex]) - Q.begin() != -1) {
                    QIndex = find(Q.begin(), Q.end(), Distance[*vertex]) - Q.begin();
                }
                else {
                    QIndex = find(Q.begin(), Q.end(), 999999) - Q.begin();
                }

                cout << *vertex << " ";
                PrPath[*vertex] = MinVertex;
                Distance[*vertex] = Distance[MinVertex] + WeightedEdges[MinVertex + "," + *vertex];
                cout << WeightedEdges[MinVertex + "," + *vertex] << " ";
                QDecreaseKey(Q, QIndex, WeightedEdges[MinVertex + "," + *vertex]);
            }
        }
        cout << "\n";

        //Replace MinVertex With Q[0]'s Corresponding Vertex
        for (map<string, int>::iterator vertex = WeightedEdges.begin(); vertex != WeightedEdges.end(); vertex++) {

            if (vertex -> second == Q[0]) {
                int FirstComma = vertex -> first.find(",", 0);
                int LastComma = vertex -> first.rfind(",", vertex -> first.size() - 1);
                string Vertex1 = vertex -> first.substr(0, FirstComma);
                string Vertex2 = vertex -> first.substr(FirstComma + 1, LastComma - FirstComma - 1);

                if (!visited[Vertex1]) {
                    MinVertex = Vertex1;
                }
                else if (!visited[Vertex2]) {
                    MinVertex = Vertex2;
                }
            }
        }
    }

    //Report Distance to The Last Vertex
    cout << "\nMinimum Distance to The Vertex " << MinVertex << ": " << Distance[MinVertex] << "\n";
    cout << "The Destination Vertex " << MinVertex << " Was Reached.\n";
    cout << VisitedVertices << " Vertices Visited.\n";
    PrintPath(PrPath, Source, MinVertex);
}

//Project 3
int main() {

    //List of Given Files
    int size = 2;
    string fileList[] = {
        "RomaniaVertices.txt",
        "RomaniaEdges.txt"
    };

    //Open Files
    fstream Vertices, Edges;
    Vertices.open(fileList[0], ios::in);
    Edges.open(fileList[1], ios::in);

    //Check if The Files Are Open
    if (Vertices.is_open() & Edges.is_open()) {

        //Loop Through Vertices to Create a Graph
        map<string, map<string, int> > GraphDetails; //Vertex, Edge, Weight
        vector<string> Graph; //Vertices
        map<string, vector<string> > AdjList; //Initialize Adjacency List (Vertex, Edges)
        string line;
        while (getline(Vertices, line)) {
            Graph.push_back(line);
        }

        //Loop Through Edges to Create a HashTable of Edges + Weights For The Graph
        map<string, int> WeightedEdges; //Edge, Weight
        vector<int> Q; //Priority Queue (Min Heap of Weights)
        while (getline(Edges, line)) {

            //Find Where The Weight + Both Vertices Begin
            int FirstComma = line.find(",", 0);
            int LastComma = line.rfind(",", line.size() - 1);

            //Find The Edge, Vertices of The Edge, Weight of The Edge
            string Edge = line.substr(0, LastComma);
            string Vertex1 = line.substr(0, FirstComma);
            string Vertex2 = line.substr(FirstComma + 1, LastComma - FirstComma - 1);
            string ReverseEdge = Vertex2 + "," + Vertex1;
            int Weight = stoi(line.substr(LastComma + 1, line.size() - LastComma));

            //Map of Edges
            WeightedEdges.insert(pair<string, int> (Edge, Weight));
            WeightedEdges.insert(pair<string, int> (ReverseEdge, Weight));

            //Create Priority Queue (Min Heap) From Edge Weights
            QInsert(Q, Weight);

            //Create an Adjacency List (Disregarding Weights)
            AdjList[Vertex1].push_back(Vertex2);
            AdjList[Vertex2].push_back(Vertex1);
        }

        //Create Graph Details
        cout << "Graph Details:\n";
        int TotalEdges = 0;
        for (map<string, vector<string> >::iterator vertex = AdjList.begin(); vertex != AdjList.end(); vertex++) {
            vector<string> Adj = vertex -> second;

            for (vector<string>::iterator adj = Adj.begin(); adj != Adj.end(); adj++) {
                string Edge = vertex -> first + "," + *adj;

                if (GraphDetails.find(*adj) == GraphDetails.end()) {
                    GraphDetails[vertex -> first][*adj] = WeightedEdges[Edge];
                    cout << "Edge: " << Edge << " " << WeightedEdges[Edge] << "\n";
                    TotalEdges++;
                }
            }
        }
        cout << TotalEdges << " Edges.\n";

        //Print Priority Queue of The Edges
        cout << "\nPriority Queue of Edge Weights Using Minimum Heap:\n";
        for (int weight = 0; weight < Q.size(); weight++) {
            cout << "Edge: " << Q[weight] << "\n";
        }
        cout << TotalEdges << " Edges.\n";

        //Print Adjacency List of The Vertices
        cout << "\nAdjacency List:\n";
        int TotalAdj = 0;
        for (map<string, vector<string> >::iterator adj = AdjList.begin(); adj != AdjList.end(); adj++) {
            cout << "    Adjacent to " << adj -> first << ":\n";
            cout << "        ";
            for (int vertex = 0; vertex != adj -> second.size(); vertex++) {
                cout << adj -> second[vertex];
                if (vertex != adj -> second.size() - 1) {
                    cout << ", ";
                }
                TotalAdj++;
            }
            cout << "\n";
        }
        cout << TotalAdj << " Adjacencies = " << TotalEdges << " Edges x " << TotalAdj / TotalEdges << ".\n";

        //Breadth First Search Using an Adjacency List, Source, Destinations
        string Source = "Arad";
        vector<string> Destinations;
        Destinations.push_back("Neamt");
        Destinations.push_back("Sibiu");
        Destinations.push_back("Craiova");
        Destinations.push_back("Bucharest");

        for (int i = 0; i < Destinations.size(); i++) {
            BFS(AdjList, Source, Destinations[i]);
        }

        //Dijkstra’s Algorithm Using a Minimum Heap Priority Queue
        DijkstraAlg(WeightedEdges, AdjList, Source, Destinations[3]);

        //Prim's Algorithm
        PrimAlg(WeightedEdges, AdjList, Source);
    }

    else {
        cout << "One or more of the files did not open properly.\nQuitting.\n";
    }

    return 0;
}