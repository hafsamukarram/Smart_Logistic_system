#include "../include/RouteEngine.hpp"

RouteEngine::RouteEngine() {}
RouteEngine::~RouteEngine() {}

void RouteEngine::addRoadSegment(const std::string& source, const std::string& destination, double distanceKm) {
    roadNetwork.addEdge(source, destination, distanceKm);
}

RouteResult RouteEngine::getShortestRoute(const std::string& startLocation, const std::string& targetLocation) const {
    return DijkstraEngine::computeShortestPath(roadNetwork, startLocation, targetLocation);
}

bool RouteEngine::verifyConnectivity(const std::string& startLocation, const std::string& targetLocation) const {
    return roadNetwork.isReachableBFS(startLocation, targetLocation);
}

void RouteEngine::displayMap() const {
    roadNetwork.displayMap();
}