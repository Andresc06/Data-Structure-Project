/* ***********************************************************
*  Name: Andres Contreras Alvarez
*  Assignment: Final Project
*  Purpose: Create a working undirected, unweighted graph class 
*           with all the standard methods for a data structure 
*           of that type.
*********************************************************** */

#include "graph.h"

Graph::Graph() {
    /* *************************************************
    Default constructor for Graph. It accepts no parameters.

    @param na : na
    @return na : na
    @exception na : na
    @note When the constructor completes, the object should
          be fully ready for use. No further set-up needed.
    * ************************************************* */
    numVertices = 0;
    numEdges = 0;
    adjList = nullptr;
}

Graph::~Graph() {
    /* *************************************************
    Destructor for Graph. It accepts no parameters.

    @param na : na
    @return na : na
    @exception na : na
    @note When the destructor completes, the object should
          be fully destroyed. No further set-up needed.
    * ************************************************* */
    clear();
}


bool Graph::addEdge(int src, int dest) {
    /* *************************************************
    Add an edge to the graph. It accepts two parameters.

    @param (int) src : The source vertex
    @param (int) dest : The destination vertex
    @return true if the edge was added successfully, false otherwise
    @exception na : na
    @note The graph is undirected, so the edge is added in both directions.
            If the edge already exists, it won't be added again.
            It stores the vertexId of new edge in the head of the adjacency list.
    * ************************************************* */
    bool added = false;
    if (src >= 0 && src < numVertices && dest >= 0 && dest < numVertices) {
        // Check if the edge already exists
        Node *temp = adjList[src];
        Node *edgeNode = temp;
        bool edgeExists = false;
        if (temp->next != nullptr) {
            // If there are edges, check if the edge to dest already exists
            temp = temp->next; // Start from the first edge
            while (temp != nullptr && !edgeExists) {
                if (temp->vertexId == dest) {
                    edgeExists = true;
                }
                temp = temp->next;
            }
        }
        // If the edge does not exist, add it
        if (!edgeExists) {
            Node *newNodeSrc = new Node;
            // Add the edge from src to dest
            newNodeSrc->vertexId = dest;
            addHead(src, newNodeSrc);
            // Add the edge from dest to src
            Node *newNodeDst = new Node;
            newNodeDst->vertexId = src;
            addHead(dest, newNodeDst);
            numEdges++;
            added = true;
        }
    }
    return added;
}

bool Graph::addVertex(int id, string* data) {
    /* *************************************************
    Add a vertex to the graph. It accepts two parameters.

    @param (int) id : The id to add to the new vertex
    @param (string) data : The data to add to the new vertex
    @return true if the vertex was added successfully, false otherwise
    @exception na : na
    @note If the vertex already exists, it won't be added again.
           The id will be stored in ascending order.
    * ************************************************* */
    bool added = false;
    if (id > 0 && data != nullptr && !data->empty()) {
        bool duplicate = false;
        int i = 0, j = 0;
        while (i < numVertices && adjList[i] && adjList[i]->data.id < id) { // Find the correct position to insert the new vertex
            i++;
        }
        if(i < numVertices && adjList[i] && adjList[i]->data.id == id) { // After searching for the position check if it is a duplicate id
            duplicate = true; // Vertex already exists
        }
        if (!duplicate) {
            Node *newNode = new Node;
            newNode->data = {id, *data};
            newNode->vertexId = i;
            newNode->next = nullptr;
            newNode->prev = nullptr;
            // Create a new adjacency list array with one additional slot
            Node **newAdjList = new Node*[numVertices + 1];
            // Insert the new vertex in the correct position
            for (j = 0; j < i; j++) {
                newAdjList[j] = adjList[j];
            }
            newAdjList[i] = newNode;
            for (j = i + 1; j <= numVertices; j++) {
                newAdjList[j] = adjList[j - 1];
            }
            for (int k = 0; k <= numVertices; k++) {
                if (newAdjList[k] != nullptr) {
                    newAdjList[k]->vertexId = k;
                }
            }
            delete[] adjList;
            adjList = newAdjList;
            numVertices++;
            added = true;        
        }
    }
    return added;
}

bool Graph::removeEdge(int src, int dest) {
    /* *************************************************
    Remove an edge from the graph. It accepts two parameters.

    @param (int) src : The source vertex
    @param (int) dest : The destination vertex
    @return true if the edge was removed successfully, false otherwise
    @exception na : na
    @note The graph is undirected, so the edge is removed in both directions.
    * ************************************************* */
    bool removed = false;
    if (src >= 0 && src < numVertices && dest >= 0 && dest < numVertices && src != dest) {
        Node *temp = adjList[src];
        Node *prev = nullptr;
        // Find the edge to remove
        while (temp != nullptr && temp->vertexId != dest) {
            prev = temp;
            temp = temp->next;
        }
        // If the edge exists, remove it
        if (temp != nullptr) {
            removeEdgeUtil(src, temp, prev);
            delete temp;
            // Now remove the edge in the other direction. Since the graph is undirected, there's must be an edge from dest to src as well.
            temp = adjList[dest];
            prev = nullptr;
            while (temp != nullptr && temp->vertexId != src) {
                prev = temp;
                temp = temp->next;
            }
            removeEdgeUtil(dest, temp, prev);
            delete temp;
            numEdges--;
            removed = true;
        }
    }
    
    return removed;
}

void Graph::removeEdgeUtil(int vertex, Node* node, Node* prev) {
    /* *************************************************
    Helper function to remove an edge from the graph. It accepts three parameters.

    @param (int) vertex : The vertex to remove the edge from
    @param (Node*) node : The node to remove
    @param (Node*) prev : The previous node in the list
    @return na : na
    @exception na : na
    @note na
    * ************************************************* */
    if (prev == nullptr) {
        // Removing the head node
        adjList[vertex] = node->next;
        if (node->next != nullptr) {
            node->next->prev = nullptr;
        }
    } else {
        // Removing a middle or tail node
        prev->next = node->next;
        if (node->next != nullptr) {
            node->next->prev = prev;
        }
    }
}

bool Graph::removeVertex(int vertex) {
    /* *************************************************
    Remove a vertex from the graph. It accepts one parameter.

    @param (int) vertex : The vertex to remove
    @return true if the vertex was removed successfully, false otherwise
    @exception na : na
    @note Since a vertex can be connected to other vertices, it is necessary 
           to remove all edges connected to this vertex.
    * ************************************************* */
    bool removed = false;
    if (vertex >= 0 && vertex < numVertices && adjList[vertex] != nullptr) {
        // Remove all edges connected to this vertex
        Node* temp = adjList[vertex];
        while (temp != nullptr) {
            removeEdge(temp->vertexId, vertex);
            temp = temp->next;
        }
        // Delete the adjacency list of the vertex
        Node* toDelete;
        while (adjList[vertex] != nullptr) {
            toDelete = adjList[vertex];
            adjList[vertex] = adjList[vertex]->next;
            delete toDelete;
        }
        // Shift the adjacency list
        for (int i = vertex; i < numVertices - 1; i++) {
            adjList[i] = adjList[i + 1];
            adjList[i]->vertexId = i;

        }
        adjList[numVertices - 1] = nullptr; // Set the last element to nullptr
        numVertices--;

        // Update the edges in the adjacency lists
        for (int i = 0; i < numVertices; i++) {
            temp = adjList[i];
            while (temp != nullptr) {
                if (temp->vertexId > vertex) {
                    temp->vertexId--; // Decrement vertexId to reflect the shift
                }
                temp = temp->next;
            }
        }
        removed = true;
    }
    return removed;
}

void Graph::printAdjacencyLists() {
    /* *************************************************
    Print the adjacency lists of the graph. It accepts no parameters.

    @param na : na
    @return na : na
    @exception na : na
    @note na
    * ************************************************* */
    Node* temp;
    for (int i = 0; i < numVertices; i++) {
        cout << "Vertex " << i + 1 << ": {";
        if(adjList[i]) {
            temp = adjList[i]->next; // Start from the first edge
        }
        while (temp != nullptr) {
            cout << temp->vertexId + 1;
            temp = temp->next;
            if (temp != nullptr) {
                cout << ", ";
            }
        }
        cout << "}" << endl;
    }
}

void Graph::DFS(int vertex) {
    /* *************************************************
    Perform Depth First Search starting from a given vertex.

    @param (int) vertex : The vertex to start the search from
    @return na : na
    @exception na : na
    @note The method will use a recursive utility function to perform the DFS.
    * ************************************************* */
    if (vertex >= 0 && vertex <= numVertices) {
        bool* visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) {
            visited[i] = false;
        }
        DFSUtil(vertex, visited); // Call the recursive utility function
        delete[] visited; // Free the visited array
    }
}

void Graph::DFSUtil(int vertex, bool* visited) {
    /* *************************************************
    Depth First Search utility function. It accepts two parameters.

    @param (int) vertex : The vertex to start the search from
    @param (bool*) visited : The visited array
    @return na : na
    @exception na : na
    @note na
    * ************************************************* */
    visited[vertex] = true;
    cout << "Visited " << vertex + 1 << endl;
    Node* temp = adjList[vertex];
    int neighbor;
    while (temp != nullptr) {
        neighbor = temp->vertexId;
        if (neighbor >= 0 && neighbor < numVertices && !visited[neighbor]) {
            DFSUtil(neighbor, visited);
        }
        temp = temp->next;
    }
}

void Graph::BFS(int vertex) {
    /* *************************************************
    Perform Breadth First Search starting from a given vertex.

    @param (int) vertex : The vertex to start the search from
    @return na : na
    @exception na : na
    @note Tna : na
    * ************************************************* */
    if (vertex >= 0 && vertex < numVertices) {
        bool* visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) {
            visited[i] = false;
        }
        // Create an array to simulate a queue
        int* queue = new int[numVertices];
        int front = 0, rear = 0;  // Index for dequeuing/enqueuing
        visited[vertex] = true;
        cout << "Visited " << vertex + 1 << endl;
        queue[rear++] = vertex; // Enqueue the starting vertex
        Node* temp;
        int currentVertex, neighbor;
        while (front < rear) {
            currentVertex = queue[front++]; // Dequeue a vertex from queue
            temp = adjList[currentVertex]; // Get all adjacent vertices of the dequeued vertex
            while (temp != nullptr) {
                neighbor = temp->vertexId;
                if (neighbor >= 0 && neighbor < numVertices && !visited[neighbor]) {
                    visited[neighbor] = true;
                    cout << "Visited " << neighbor + 1 << endl;
                    queue[rear++] = neighbor;  // Enqueue neighbor
                }
                temp = temp->next;  // Move to next adjacent node
            }
        }
        delete[] visited;
        delete[] queue;
    }
}

void Graph::clear() {
    /* *************************************************
    Clear the graph. It accepts no parameters.

    @param na : na
    @return na : na
    @exception na : na
    @note The method will use a utility function to clear the graph.
    * ************************************************* */
    for (int i = 0; i < numVertices; i++) {
        if(adjList[i]) {
            clearUtil(adjList[i]);
            adjList[i] = nullptr;
        }
    }
    numVertices = 0;
    numEdges = 0;
}

void Graph::clearUtil(Node* node) {
    /* *************************************************
    Clear the nodes of the graph. It accepts one parameter.

    @param (Node*) node : The node to clear
    @return na : na
    @exception na : na
    @note na : na
    * ************************************************* */
    Node *next;
    while (node != nullptr) {
        next = node->next;
        delete node;
        node = next;
    }
}

bool Graph::getVertexValue(int vertex, Data* data) {
    /* *************************************************
    Get the data of a vertex. It accepts two parameters.

    @param (int) vertex : The vertex to get
    @param (Data*) data : The data to store the vertex value
    @return true if the vertex exists, false otherwise
    @exception na : na
    @note na
    * ************************************************* */
    bool found = false;
    if (adjList[vertex]) {
            *data = adjList[vertex]->data;
            found = true;
    }
    else {
        data->id = -1;
        data->data = "";
    }
    return found;
}

bool Graph::vertexExists(int vertex) {
    /* *************************************************
    Check if a vertex exists in the graph. It accepts one parameter.

    @param (int) vertex : The vertex to check
    @return true if the vertex exists, false otherwise
    @exception na : na
    @note na
    * ************************************************* */
    bool exists = false;
    if (adjList[vertex] != nullptr) {
        exists = true;
    }
    return exists;
}

bool Graph::idExists(int id) {
    /* *************************************************
    Check if an id exists in the graph. It accepts one parameter.

    @param (int) id : The id to check
    @return true if the id exists, false otherwise
    @exception na : na
    @note Since the graph lists the vertices in ascending order, it is possible to
          check if the id exists in the graph using a binary search -> O(log2𝑛).
    * ************************************************* */
    bool exists = false;
    if(numVertices > 0 && adjList != nullptr) {
        int low = 0, mid;
        int high = numVertices - 1;
        while (low <= high && !exists) {
            mid = low + (high - low) / 2;
            if (adjList[mid] && adjList[mid]->data.id == id) {
                exists = true;
            }
            // Adjust the search range if not found
            else if (adjList[mid] && adjList[mid]->data.id < id) {
                low = mid + 1; // Search in the right half
            } else {
                high = mid - 1; // Search in the left half
            }
        }
    }
    return exists;
}

bool Graph::isAdjacent(int src, int dest) {
    /* *************************************************
    Check if two vertices are adjacent. It accepts two parameters.

    @param (int) src : The source vertex
    @param (int) dest : The destination vertex
    @return true if the vertices are adjacent, false otherwise
    @exception na : na
    @note na
    * ************************************************* */
    bool adjacent = false;
    if (src >= 0 && src < numVertices && dest >= 0 && dest < numVertices && src != dest) {
        Node* temp = adjList[src];
        while (temp != nullptr && !adjacent) {
            if (temp->vertexId == dest) {
                adjacent = true;
            }
            temp = temp->next;
        }
    }
    return adjacent;
}

int Graph::getNumVertices() {
    /* *************************************************
    Get the number of vertices in the graph. It accepts no parameters.

    @param na : na
    @return The number of vertices in the graph
    @exception na : na
    @note The graph is undirected, so the number of vertices is removed in both directions.
    * ************************************************* */
    return numVertices;
}

int Graph::getNumEdges() {
    /* *************************************************
    Get the number of edges in the graph. It accepts no parameters.

    @param na : na
    @return The number of edges in the graph
    @exception na : na
    @note The graph is undirected, so the number of edges is removed in both directions.
    * ************************************************* */
    return numEdges;
}

bool Graph::isEmpty() {
    /* *************************************************
    Check if the graph is empty. It accepts no parameters.

    @param na : na
    @return true if the graph is empty, false otherwise
    @exception na : na
    @note The graph is undirected, so the graph is empty in both directions.
    * ************************************************* */
    return numEdges == 0;
}

void Graph::addHead(int vertex, Node* newNode) {
    /* *************************************************
    Add a node to the head of the list for a given vertex. It accepts two parameters.
    
    @param (int) vertex : The vertex to add the node to
    @param (Node*) newNode : The new node to add
    @return na : na
    @exception na : na
    @note na : na
    * ************************************************* */
    newNode->next = adjList[vertex]->next;
    newNode->prev = adjList[vertex];
    if (adjList[vertex]->next != nullptr) {
        adjList[vertex]->next->prev = newNode; // Update the previous pointer of the existing head
    }
    adjList[vertex]->next = newNode;
}