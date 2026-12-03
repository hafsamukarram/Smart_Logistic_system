#ifndef ROUTEENGINE_HPP
#define ROUTEENGINE_HPP

#include <string>
#include "Graph.hpp"
#include "DijkstraEngine.hpp"

class RouteEngine {
private:
    Graph roadNetwork;

public:
    RouteEngine();
    ~RouteEngine();

    void addRoadSegment(const std::string& source, const std::string& destination, double distanceKm);
    RouteResult getShortestRoute(const std::string& startLocation, const std::string& targetLocation) const;
    bool verifyConnectivity(const std::string& startLocation, const std::string& targetLocation) const;
    void displayMap() const;
    Graph& getGraph() { return roadNetwork; }
};

#endif