#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <iostream>
#include <string>

struct EdgeNode {
    int targetVertex;
    double weight;
    EdgeNode* next;

    EdgeNode(int target, double w) : targetVertex(target), weight(w), next(nullptr) {}
};

struct Vertex {
    std::string name;
    EdgeNode* head;

    Vertex() : name(""), head(nullptr) {}
    Vertex(const std::string& n) : name(n), head(nullptr) {}
};

class Graph {
private:
    Vertex* vertices;
    int capacity;
    int numVertices;

    void resize(int newCapacity) {
        Vertex* newVertices = new Vertex[newCapacity];
        for (int i = 0; i < numVertices; ++i) {
            newVertices[i] = vertices[i];
        }
        delete[] vertices;
        vertices = newVertices;
        capacity = newCapacity;
    }

public:
    Graph(int initialCapacity = 10) : capacity(initialCapacity), numVertices(0) {
        vertices = new Vertex[capacity];
    }

    ~Graph() {
        clear();
        delete[] vertices;
    }

    void clear() {
        for (int i = 0; i < numVertices; ++i) {
            EdgeNode* current = vertices[i].head;
            while (current) {
                EdgeNode* prev = current;
                current = current->next;
                delete prev;
            }
            vertices[i].head = nullptr;
        }
        numVertices = 0;
    }

    int addVertex(const std::string& name) {
        int existingIndex = getVertexIndex(name);
        if (existingIndex != -1) return existingIndex;

        if (numVertices == capacity) {
            resize(capacity * 2);
        }

        vertices[numVertices] = Vertex(name);
        return numVertices++;
    }

    int getVertexIndex(const std::string& name) const {
        for (int i = 0; i < numVertices; ++i) {
            if (vertices[i].name == name) return i;
        }
        return -1;
    }

    std::string getVertexName(int index) const {
        if (index >= 0 && index < numVertices) return vertices[index].name;
        return "";
    }

    void addEdge(const std::string& source, const std::string& dest, double weight) {
        int u = addVertex(source);
        int v = addVertex(dest);

        // Undirected graph representation (bi-directional road network)
        EdgeNode* edge1 = new EdgeNode(v, weight);
        edge1->next = vertices[u].head;
        vertices[u].head = edge1;

        EdgeNode* edge2 = new EdgeNode(u, weight);
        edge2->next = vertices[v].head;
        vertices[v].head = edge2;
    }

    int getNumVertices() const { return numVertices; }
    EdgeNode* getAdjacencyList(int u) const {
        if (u >= 0 && u < numVertices) return vertices[u].head;
        return nullptr;
    }

    // BFS Reachability Check
    bool isReachableBFS(const std::string& source, const std::string& dest) const {
        int start = getVertexIndex(source);
        int target = getVertexIndex(dest);

        if (start == -1 || target == -1) return false;
        if (start == target) return true;

        bool* visited = new bool[numVertices]();
        int* queue = new int[numVertices];
        int front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        bool found = false;
        while (front < rear) {
            int current = queue[front++];
            if (current == target) {
                found = true;
                break;
            }

            EdgeNode* edge = vertices[current].head;
            while (edge) {
                if (!visited[edge->targetVertex]) {
                    visited[edge->targetVertex] = true;
                    queue[rear++] = edge->targetVertex;
                }
                edge = edge->next;
            }
        }

        delete[] visited;
        delete[] queue;
        return found;
    }

    void displayMap() const {
        std::cout << "--- Karachi Delivery Network Graph ---\n";
        for (int i = 0; i < numVertices; ++i) {
            std::cout << "Location [" << vertices[i].name << "] connects to:\n";
            EdgeNode* edge = vertices[i].head;
            while (edge) {
                std::cout << "   -> " << vertices[edge->targetVertex].name << " (" << edge->weight << " km)\n";
                edge = edge->next;
            }
        }
    }
};

#endif