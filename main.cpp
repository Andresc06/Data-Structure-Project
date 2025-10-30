/* ***********************************************************
*  Name: Andres Contreras Alvarez
*  Assignment: Final Project
*  Purpose: Create a working undirected, unweighted graph class 
*           with all the standard methods for a data structure 
*           of that type.
*********************************************************** */

#include "main.h"

int main() {
    /* *************************************************
     * This function is the application driver. It uses and tests
     * the graph class.
     * 
     * @param na : na
     * @return (int) : application exit code
     * @exception na : na
     * @note na
    * ************************************************* */

    /* test data */
    srand(time(NULL));

    const int testdatasize = BASE + (rand() % OFFSET + 1);
    int ids[testdatasize];
    int random;
    string strs[testdatasize];

    char buffer[BUFFERSIZE];
    for (int i = 0; i < testdatasize; i++) {
        ids[i] = rand() % MAXID + 1;
        for (int j = 0; j < BUFFERSIZE - 1; j++) {
            buffer[j] = 'a' + i;
        }
        buffer[BUFFERSIZE - 1] = '\0';
        strs[i] = buffer;
    }
    ids[testdatasize-2] = ids[testdatasize-3];
    strs[testdatasize-2] = "known duplicate";
    ids[testdatasize-1] = - 1;
    strs[testdatasize-1] = "known bad";

    /* Show test data */
    cout << "Showing Test Data (" << testdatasize << " entries)..." << endl;
    for (int i = 0; i < testdatasize; i++) {
        cout << ids[i] << " : " << strs[i] << endl;
    }
    cout << endl;

    /* test graph */
    Graph *graph = new Graph();

    cout << "Graph created" << endl;
    if(graph->isEmpty()) {
        cout << "Graph is empty" << endl;
    }
    else {
        cout << "Graph is not empty" << endl;
    }
    cout << "Graph vertices: " << graph->getNumVertices() << endl;
    cout << "Graph edges: " << graph->getNumEdges() << endl;

    cout << "\nAdding vertices..." << endl;
    for (int i = 0; i < testdatasize; i++) {
        if(graph->addVertex(ids[i], &strs[i])) {
            cout << "Success. Vertex inserted." << endl;
        }
        else {
            cout << "Failed, vertex not inserted. Duplicate ID or bad entry." << endl;
        }
    }
    cout << "There are " << graph->getNumVertices() << " vertices in the graph." << endl;

    cout << "\nAdding edges..." << endl;
    for (int i = 0; i < testdatasize; i++) {
        do {
            random = rand() % graph->getNumVertices();
        } while (random == i); // Ensure the two vertices are different
        cout << "Adding edge between " << i + 1 << " and " << random + 1 << endl;
        if(graph->addEdge(i, random)) {
            cout << "Success. Edge created." << endl;
        }
        else {
            cout << "Failed, edge not created. It already exists or bad entry." << endl;
        }
    }
    cout << "\nThere are " << graph->getNumEdges() << " edges in the graph." << endl;

    // Print all linked list elements of each vertex
    cout << "\nGraph Adjancency Lists:" << endl;
    graph->printAdjacencyLists();

    // Test empty string
    cout << "\nAdding empty string..." << endl;
    string emptyString = "";
    if(!graph->addVertex(0, &emptyString)) {
        cout << "Empty string was not inserted." << endl;
    }
    
    cout << "\nCreating a spanning tree to connect all vertices..." << endl;
    for (int i = 0; i < graph->getNumVertices() - 1; i++) {
        if (graph->addEdge(i, i + 1)) {
            cout << "Edge added between " << i + 1 << " and " << i + 2 << endl;
        }
    }

    // Print all linked list elements of each vertex
    cout << "\nGraph Adjancency List:" << endl;
    graph->printAdjacencyLists();

    // Check if two vertices are adjacent but only some of them
    cout << "\nCheck if two vertices are adjacent" << endl;
    for (int i = 0; i < testdatasize; i++) {
        random = rand() % graph->getNumVertices();
        cout << "Checking if vertex " << i + 1 << " is adjacent to vertex " << random + 1 << endl;
        if(graph->isAdjacent(i, random)) {
            cout << "Success. Vertices are adjacent." << endl;
        }
        else {
            cout << "Failed, vertices are not adjacent." << endl;
        }
    }

    cout << "\nDo DFS" << endl;
    random = rand() % graph->getNumVertices();
    cout << "Starting from vertex "<< random + 1 << endl;
    graph->DFS(random);

    cout << "\nDo BFS" << endl;
    random = rand() % graph->getNumVertices();
    cout << "Starting from vertex "<< random + 1 << endl;
    graph->BFS(random);

    // Get vertex value
    cout << "\nGet vertex value" << endl;
    Data data;
    for (int i = 0; i < graph->getNumVertices(); i++) {
        if(graph->getVertexValue(i, &data)) {
            cout << "Success. Vertex " << i + 1 << " found. Value-> ID: " << data.id << " Info: " << data.data << endl;
        }
        else {
            cout << "Failed, vertex not found." << endl;
        }
    }

    // Remove edges
    cout << "\nRemoving edges" << endl;
    for (int i = graph->getNumVertices() - 1; i >= 0; i--) {
        do {
            random = rand() % graph->getNumVertices();
        } while (random == i); // Ensure the two vertices are different
        cout << "Removing edge between " << i + 1 << " and " << random + 1 << endl;
        if(graph->removeEdge(i, random)) {
            cout << "Success. Edge removed." << endl;
        }
        else {
            cout << "Failed, edge not removed. It does not exist." << endl;
        }
    }
    cout << "\nThere are " << graph->getNumEdges() << " edges in the graph." << endl;

    // Print all linked list elements of each vertex
    cout << "\nGraph Adjancency Lists:" << endl;
    graph->printAdjacencyLists();

    //Remove the first, middle, and last vertices and one non-existent vertex
    // First
    cout << "\nTrying to remove the first vertex..." << endl;
    if(graph->removeVertex(0)) {
        cout << "Success vertex was removed" << endl;
    }
    else {
        cout << "Failed vertex was not removed" << endl;
    }

    // Middle
    cout << "Trying to remove the middle vertex..." << endl;
    if(graph->removeVertex(graph->getNumVertices() / 2)) {
        cout << "Success vertex removed" << endl;
    }
    else {
        cout << "Failed vertex was not removed" << endl;
    }

    // Last
    cout << "Trying to remove the last vertex..." << endl;
    if(graph->removeVertex(graph->getNumVertices() - 1)) {
        cout << "Success vertex removed" << endl;
    }
    else {
        cout << "Failed vertex was not removed" << endl;
    }

    // Non-existent
    cout << "Trying to remove a non-existent vertex: " << graph->getNumVertices() + 1 << "..." << endl;
    if(graph->removeVertex(graph->getNumVertices() + 1)) {
        cout << "Success vertex " << graph->getNumVertices() + 1 << " removed" << endl;
    }
    else {
        cout << "Failed vertex " << graph->getNumVertices() + 1 << " was not removed" << endl;
    }

    // Print all linked list elements of each vertex
    cout << "\nGraph Adjancency Lists:" << endl;
    graph->printAdjacencyLists();

    // Check if id exists
    cout << "\nCheck if id exists" << endl;
    for (int i = 0; i < testdatasize; i++) {
        if(graph->idExists(ids[i])) {
            cout << "Success. ID " << ids[i] << " found." << endl;
        }
        else {
            cout << "Failed, ID " << ids[i] << " not found." << endl;
        }
    }

    // Clear the graph
    cout << "\nClearing the graph..." << endl;
    graph->clear();
    if(graph->isEmpty()) {
        cout << "Graph is empty" << endl;
    }
    else {
        cout << "Graph is not empty" << endl;
    }
    cout << "Graph vertices: " << graph->getNumVertices() << endl;
    cout << "Graph edges: " << graph->getNumEdges() << endl;
    cout << endl;



    /*
     * Stress test the Graph class
     * This code will insert and remove RMULTIPLIER times the number of test data entries into the graph.
     * The stress test will show how well the graph performs under heavy load.
    */
    int success = 0;
    int fail = 0;
    cout << "\nStress test the graph class" << endl;
    cout << endl;

    // Stress test the graph class for insertions of vertices
    cout << "Stress Testing Graph for insertions of vertices..." << endl;
    for (int i = 1; i <= testdatasize * RMULTIPLIER; i++) {
        random = rand() % testdatasize;
        if(graph->addVertex(i, &strs[random])) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for insertions of edges
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for insertions of edges..." << endl;
    for (int i = 0; i < testdatasize * RMULTIPLIER; i++) {
        do {
            random = rand() % graph->getNumVertices();
        } while (random == i); // Ensure the two vertices are different
        if(graph->addEdge(i, random)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for retrievals of values
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for retrieval of values..." << endl;
    for (int i = 0; i < testdatasize * RMULTIPLIER; i++) {
        if(graph->getVertexValue(i, &data)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for checks of adjacency
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for checks of adjacency..." << endl;
    for (int i = 0; i <= testdatasize * RMULTIPLIER; i++) {
        do {
            random = rand() % graph->getNumVertices();
        } while (random == i); // Ensure the two vertices are different
        if(graph->isAdjacent(i, random)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for checks of existence of IDs
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for checks of existence of IDs..." << endl;
    for (int i = 0; i < testdatasize * RMULTIPLIER; i++) {
        if(graph->vertexExists(i)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for removals of edges
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for removals of edges..." << endl;
    for (int i = 0; i <= testdatasize * RMULTIPLIER; i++) {
        do {
            random = rand() % graph->getNumVertices();
        } while (random == i); // Ensure the two vertices are different
        if(graph->removeEdge(i, random)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << endl;

    // Stress test the graph class for removals of vertices
    success = 0;
    fail = 0;
    cout << "Stress Testing Graph for removals of vertices..." << endl;
    for (int i = (testdatasize * RMULTIPLIER) - 1; i >= 0; i--) {
        if(graph->removeVertex(i)) {
            success++;
        }
        else {
            fail++;
        }
    }
    // Print the results
    cout << "Success: " << success << endl;
    cout << "Failed: " << fail << endl;
    cout << "There are " << graph->getNumVertices() << " vertices in the graph." << endl;
    cout << endl;

    // Delete the graph
    cout << "Deleting graph..." << endl;
    delete graph;
    cout << "Graph deleted." << endl;
}