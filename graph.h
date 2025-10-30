/* ***********************************************************
*  Name: Andres Contreras Alvarez
*  Assignment: Final Project
*  Purpose: Create a working undirected, unweighted graph class 
*           with all the standard methods for a data structure 
*           of that type.
*********************************************************** */

#ifndef GRAPH_H
#define GRAPH_H

#include "data.h"
#include <iostream>

using std::cout;
using std::endl;

class Graph {

public:

    /**********************
    Constructors/Destructor
    ***********************/
    Graph();
    ~Graph();

    /**********************
    * Setters/Mutators
    ***********************/
    bool addEdge(int, int);
    bool addVertex(int, string*);
    bool removeEdge(int, int);
    bool removeVertex(int);
    void clear();
   
    /**********************
    * Getters/Accessors
    **********************/
    bool getVertexValue(int, Data*);
    void DFS(int);
    void BFS(int);
    bool vertexExists(int);
    bool idExists(int);
    bool isAdjacent(int, int);
    int getNumVertices();
    int getNumEdges();
    bool isEmpty();
    void printAdjacencyLists();
   
private:

    /**********************
    * Methods
    ***********************/
    void addHead(int, Node*);
    void removeEdgeUtil(int, Node*, Node*);
    void DFSUtil(int, bool*);
    void clearUtil(Node*);

    /**********************
    * Attributes
    ***********************/
    Node **adjList;
    int numVertices;
    int numEdges;
};

#endif // GRAPH_H