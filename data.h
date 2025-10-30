/* ***********************************************************
*  Name: Andres Contreras Alvarez
*  Assignment: Final Project
*  Purpose: Create a working undirected, unweighted graph class 
*           with all the standard methods for a data structure 
*           of that type.
*********************************************************** */

#ifndef DATA_H
#define DATA_H

#include <string>
using std::string;

struct Data {
    int id;
    string data;
};

struct Node {
    int vertexId;
    Data data;
    Node *next;
    Node *prev;
};

#endif /* DATA_H */

