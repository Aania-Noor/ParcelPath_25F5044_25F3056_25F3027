#include "CityGraph.h"
using namespace std;
CityGraph::CityGraph(int initialCapacity) {
    if (initialCapacity < 4) initialCapacity = 4;
    capacity = initialCapacity;
    vertexCount = 0;
    locations = new string[capacity];
    adjList = new EdgeNode * [capacity];
    adjMatrix = new int* [capacity];
    for (int i = 0; i < capacity; i++) {
        adjList[i] = nullptr;
        adjMatrix[i] = new int[capacity];
        for (int j = 0; j < capacity; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}
CityGraph::~CityGraph() {
    // free adjacency list nodes
    for (int i = 0; i < vertexCount; i++) {
        EdgeNode* cur = adjList[i];
        while (cur != nullptr) {
            EdgeNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
    delete[] adjList;
    for (int i = 0; i < capacity; i++) {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
    delete[] locations;
}
void CityGraph::grow() {
    int newCap = capacity * 2;
    string* newLocs = new string[newCap];
    EdgeNode** newList = new EdgeNode * [newCap];
    int** newMat = new int* [newCap];

    // copy existing vertices and matrix values into larger arrays
    for (int i = 0; i < newCap; i++) {
        newLocs[i] = (i < vertexCount) ? locations[i] : "";
        newList[i] = (i < vertexCount) ? adjList[i] : nullptr;
        newMat[i] = new int[newCap];
        for (int j = 0; j < newCap; j++) {
            if (i < vertexCount && j < vertexCount) {
                newMat[i][j] = adjMatrix[i][j];
            }
            else {
                newMat[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < capacity; i++) {
        delete[] adjMatrix[i];
    }
    delete[] adjMatrix;
    delete[] adjList;
    delete[] locations;
    locations = newLocs;
    adjList = newList;
    adjMatrix = newMat;
    capacity = newCap;
}
int CityGraph::getVertexCount() const { return vertexCount; }
int CityGraph::getEdgeCount() const {
    int total = 0;
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            if (adjMatrix[i][j] > 0) total++;
        }
    }
    return total;
}
int CityGraph::findLocation(const string& name) const {
    for (int i = 0; i < vertexCount; i++) {
        if (locations[i] == name) return i;
    }
    return -1;
}
string CityGraph::getLocationName(int index) const {
    if (index < 0 || index >= vertexCount) return "";
    return locations[index];
}

bool CityGraph::addLocation(const string& name) {
    if (name == "" || findLocation(name) != -1) return false;
    if (vertexCount == capacity) grow();
    locations[vertexCount] = name;
    adjList[vertexCount] = nullptr;
    vertexCount++;
    return true;
}

bool CityGraph::addRoad(const string& srcName, const string& destName, int weight) {
    if (weight <= 0) return false;
    int u = findLocation(srcName);
    int v = findLocation(destName);
    if (u == -1 || v == -1 || u == v) return false;

    // update weight if road already exists between u and v
    if (adjMatrix[u][v] > 0) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight;
        for (EdgeNode* cur = adjList[u]; cur != nullptr; cur = cur->next) {
            if (cur->destIndex == v) { cur->weight = weight; break; }
        }
        for (EdgeNode* cur = adjList[v]; cur != nullptr; cur = cur->next) {
            if (cur->destIndex == u) { cur->weight = weight; break; }
        }
        return true;
    }

    adjMatrix[u][v] = weight;
    adjMatrix[v][u] = weight;

    // add undirected edge to both adjacency lists
    EdgeNode* nodeU = new EdgeNode;
    nodeU->destIndex = v;
    nodeU->weight = weight;
    nodeU->next = adjList[u];
    adjList[u] = nodeU;

    EdgeNode* nodeV = new EdgeNode;
    nodeV->destIndex = u;
    nodeV->weight = weight;
    nodeV->next = adjList[v];
    adjList[v] = nodeV;

    return true;
}

void CityGraph::displayNetwork() const {
    if (vertexCount == 0) {
        cout << "  (city network is empty)\n";
        return;
    }
    cout << "Adjacency List Representation:\n";
    for (int i = 0; i < vertexCount; i++) {
        cout << "  " << locations[i] << " -> ";
        EdgeNode* cur = adjList[i];
        if (cur == nullptr) {
            cout << "(no roads)";
        }
        while (cur != nullptr) {
            cout << locations[cur->destIndex] << " (" << cur->weight << " km)";
            if (cur->next != nullptr) cout << ", ";
            cur = cur->next;
        }
        cout << "\n";
    }

    cout << "\nAdjacency Matrix Representation (distances in km):\n";
    for (int i = 0; i < vertexCount; i++) {
        cout << "  [" << i << "] " << locations[i] << ": ";
        for (int j = 0; j < vertexCount; j++) {
            cout << adjMatrix[i][j] << " ";
        }
        cout << "\n";
    }
}

void CityGraph::bfsTraversal(const string& startName, const string& targetName) const {
    int start = findLocation(startName);
    if (start == -1) {
        cout << "  Starting location not found.\n";
        return;
    }

    bool* visited = new bool[vertexCount];
    int* queue = new int[vertexCount];
    for (int i = 0; i < vertexCount; i++) visited[i] = false;

    int front = 0, rear = 0;
    visited[start] = true;
    queue[rear++] = start;

    cout << "  BFS Order: ";
    bool first = true;
    while (front < rear) {
        int u = queue[front++];
        if (!first) cout << " -> ";
        cout << locations[u];
        first = false;

        for (int v = 0; v < vertexCount; v++) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
    cout << "\n";

    // check reachability if target location was given
    if (targetName != "") {
        int target = findLocation(targetName);
        if (target == -1) {
            cout << "  Destination '" << targetName << "' does not exist in network.\n";
        }
        else if (visited[target]) {
            cout << "  Reachability: " << targetName << " IS reachable from " << startName << ".\n";
        }
        else {
            cout << "  Reachability: " << targetName << " is NOT reachable from " << startName << ".\n";
        }
    }

    delete[] queue;
    delete[] visited;
}

void CityGraph::dfsHelper(int current, bool* visited, int* order, int& orderCount) const {
    visited[current] = true;
    order[orderCount++] = current;
    for (int v = 0; v < vertexCount; v++) {
        if (adjMatrix[current][v] > 0 && !visited[v]) {
            dfsHelper(v, visited, order, orderCount);
        }
    }
}

void CityGraph::dfsTraversal(const string& startName, const string& targetName) const {
    int start = findLocation(startName);
    if (start == -1) {
        cout << "  Starting location not found.\n";
        return;
    }

    bool* visited = new bool[vertexCount];
    int* order = new int[vertexCount];
    for (int i = 0; i < vertexCount; i++) visited[i] = false;
    int orderCount = 0;

    dfsHelper(start, visited, order, orderCount);

    cout << "  DFS Order: ";
    for (int i = 0; i < orderCount; i++) {
        if (i > 0) cout << " -> ";
        cout << locations[order[i]];
    }
    cout << "\n";

    if (targetName != "") {
        int target = findLocation(targetName);
        if (target == -1) {
            cout << "  Destination '" << targetName << "' does not exist in network.\n";
        }
        else if (visited[target]) {
            cout << "  Reachability: " << targetName << " IS reachable from " << startName << ".\n";
        }
        else {
            cout << "  Reachability: " << targetName << " is NOT reachable from " << startName << ".\n";
        }
    }

    delete[] order;
    delete[] visited;
}

void CityGraph::findShortestPath(const string& srcName, const string& destName) const {
    int src = findLocation(srcName);
    int dest = findLocation(destName);
    if (src == -1 || dest == -1) {
        cout << "  Source or destination location not found.\n";
        return;
    }

    const int INF = 1000000000;
    int* dist = new int[vertexCount];
    int* parent = new int[vertexCount];
    bool* visited = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[src] = 0;

    // find shortest path using dijkstra's algorithm
    for (int count = 0; count < vertexCount; count++) {
        int u = -1;
        int bestDist = INF;
        for (int i = 0; i < vertexCount; i++) {
            if (!visited[i] && dist[i] < bestDist) {
                bestDist = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == dest) break;
        visited[u] = true;

        // relax neighboring edges
        for (EdgeNode* cur = adjList[u]; cur != nullptr; cur = cur->next) {
            int v = cur->destIndex;
            if (!visited[v] && dist[u] + cur->weight < dist[v]) {
                dist[v] = dist[u] + cur->weight;
                parent[v] = u;
            }
        }
    }

    if (dist[dest] == INF) {
        cout << "  No route exists between " << srcName << " and " << destName << ".\n";
    }
    else {
        // backtrack from destination to source using parent array
        int* path = new int[vertexCount];
        int pathLen = 0;
        for (int cur = dest; cur != -1; cur = parent[cur]) {
            path[pathLen++] = cur;
        }
        cout << "  Source: " << srcName << "\n";
        cout << "  Destination: " << destName << "\n";
        cout << "  Recommended Route:\n  ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << locations[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\n  Total Distance: " << dist[dest] << " km\n";
        delete[] path;
    }

    delete[] visited;
    delete[] parent;
    delete[] dist;
}

void CityGraph::generateMST() const {
    if (vertexCount == 0) {
        cout << "  (city network is empty)\n";
        return;
    }

    const int INF = 1000000000;
    int* key = new int[vertexCount];
    int* parent = new int[vertexCount];
    bool* inMST = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++) {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }
    key[0] = 0;

    // prim's algorithm to build minimum spanning tree
    for (int count = 0; count < vertexCount; count++) {
        int u = -1;
        int minKey = INF;
        for (int i = 0; i < vertexCount; i++) {
            if (!inMST[i] && key[i] < minKey) {
                minKey = key[i];
                u = i;
            }
        }
        if (u == -1) break;
        inMST[u] = true;

        for (EdgeNode* cur = adjList[u]; cur != nullptr; cur = cur->next) {
            int v = cur->destIndex;
            if (!inMST[v] && cur->weight < key[v]) {
                key[v] = cur->weight;
                parent[v] = u;
            }
        }
    }

    int totalCost = 0;
    int connectedEdges = 0;
    cout << "  Minimum Spanning Tree Connections:\n";
    for (int i = 1; i < vertexCount; i++) {
        if (parent[i] != -1) {
            cout << "    " << locations[parent[i]] << " <-> " << locations[i]
                << " (" << key[i] << " km)\n";
            totalCost += key[i];
            connectedEdges++;
        }
    }

    if (connectedEdges < vertexCount - 1) {
        cout << "  Warning: Network is disconnected; MST spans only the connected component.\n";
    }
    cout << "  Total Minimum Network Cost: " << totalCost << " km\n";

    delete[] inMST;
    delete[] parent;
    delete[] key;
}

// overloaded stream insertion operator to print graph summary
ostream& operator<<(ostream& out, const CityGraph& graph) {
    out << "City Network: " << graph.vertexCount << " locations, "
        << graph.getEdgeCount() << " roads";
    return out;
}