#ifndef DIJKSTRAENGINE_HPP
#define DIJKSTRAENGINE_HPP

#include <string>
#include "Graph.hpp"
#include "PriorityQueue.hpp"

struct RouteResult {
    double totalDistance;
    std::string pathString;
    bool pathFound;
};

class DijkstraEngine {
public:
    static RouteResult computeShortestPath(const Graph& graph, const std::string& startNode, const std::string& targetNode) {
        RouteResult result{0.0, "", false};

        int src = graph.getVertexIndex(startNode);
        int dest = graph.getVertexIndex(targetNode);
        int n = graph.getNumVertices();

        if (src == -1 || dest == -1 || n == 0) {
            return result;
        }

        const double INF = 1e9;
        double* dist = new double[n];
        int* parent = new int[n];
        bool* visited = new bool[n]();

        for (int i = 0; i < n; ++i) {
            dist[i] = INF;
            parent[i] = -1;
        }

        dist[src] = 0.0;

        PriorityQueue<int> pq;
        pq.insert(src, 100000);

        while (!pq.isEmpty()) {
            int u = pq.extractMin();

            if (visited[u]) continue;
            visited[u] = true;

            if (u == dest) break;

            EdgeNode* edge = graph.getAdjacencyList(u);
            while (edge) {
                int v = edge->targetVertex;
                double weight = edge->weight;

                if (!visited[v] && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    
                    int priorityVal = 100000 - static_cast<int>(dist[v] * 10);
                    pq.insert(v, priorityVal);
                }
                edge = edge->next;
            }
        }

        if (dist[dest] < INF) {
            result.totalDistance = dist[dest];
            result.pathFound = true;

            int* pathStack = new int[n];
            int pathSize = 0;
            int curr = dest;

            while (curr != -1) {
                pathStack[pathSize++] = curr;
                curr = parent[curr];
            }

            std::string fullPath = "";
            for (int i = pathSize - 1; i >= 0; --i) {
                fullPath += graph.getVertexName(pathStack[i]);
                if (i > 0) fullPath += " -> ";
            }
            result.pathString = fullPath;

            delete[] pathStack;
        }

        delete[] dist;
        delete[] parent;
        delete[] visited;

        return result;
    }
};

#endif
