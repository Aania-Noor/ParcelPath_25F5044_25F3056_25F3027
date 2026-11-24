#ifndef CITYGRAPH_H
#define CITYGRAPH_H
#include <iostream>
#include <string>
// weighted graph stored as both an adjacency list and an adjacency matrix
class CityGraph {
private:
    struct EdgeNode {
        int destIndex;
        int weight;
        EdgeNode* next;
    };
    std::string* locations;
    EdgeNode** adjList;
    int** adjMatrix;
    int vertexCount;
    int capacity;
    // disable copying to avoid double free on dynamic arrays
    CityGraph(const CityGraph&);
    CityGraph& operator=(const CityGraph&);
    void grow();
    void dfsHelper(int current, bool* visited, int* order, int& orderCount) const;
public:
    CityGraph(int initialCapacity = 10);
    ~CityGraph();
    int getVertexCount() const;
    int getEdgeCount() const;
    int findLocation(const std::string& name) const;
    std::string getLocationName(int index) const;
    bool addLocation(const std::string& name);
    bool addRoad(const std::string& srcName, const std::string& destName, int weight);
    void displayNetwork() const;
    void bfsTraversal(const std::string& startName, const std::string& targetName = "") const;
    void dfsTraversal(const std::string& startName, const std::string& targetName = "") const;
    void findShortestPath(const std::string& srcName, const std::string& destName) const;
    void generateMST() const;
    friend std::ostream& operator<<(std::ostream& out, const CityGraph& graph);
};

#endif