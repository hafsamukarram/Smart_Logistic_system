#include <iostream>
#include "../include/DispatchHistoryEngine.hpp"

DispatchHistoryEngine::DispatchHistoryEngine(OrderFleetManager& ofm, RouteEngine& re)
    : fleetManager(ofm), routeEngine(re) {}

DispatchHistoryEngine::~DispatchHistoryEngine() {}

bool DispatchHistoryEngine::processNextDispatch(const std::string& warehouseNode) {
    PriorityQueue<Order>& pq = fleetManager.getPendingQueue();

    if (pq.isEmpty()) {
        std::cout << "[Dispatch Engine] No pending orders in queue.\n";
        return false;
    }

    Order nextOrder = pq.extractMin();

    // Verify order hasn't been cancelled in Hash Table
    Order liveOrder;
    if (!fleetManager.getOrder(nextOrder.id, liveOrder) || liveOrder.status == OrderStatus::CANCELLED) {
        std::cout << "[Dispatch Engine] Order " << nextOrder.id << " was cancelled or removed. Skipping.\n";
        return false;
    }

    // Match vehicle capacity
    Vehicle suitableVehicle;
    if (!fleetManager.findAvailableVehicle(nextOrder.weight, suitableVehicle)) {
        std::cout << "[Dispatch Engine] No available vehicle with capacity >= " << nextOrder.weight << "kg for Order " << nextOrder.id << ".\n";
        // Re-enqueue order
        pq.insert(nextOrder, static_cast<int>(nextOrder.priority));
        return false;
    }

    // Verify graph reachability
    if (!routeEngine.verifyConnectivity(warehouseNode, nextOrder.destination)) {
        std::cout << "[Dispatch Engine] Destination " << nextOrder.destination << " is unreachable from " << warehouseNode << ".\n";
        return false;
    }

    // Compute route via Dijkstra
    RouteResult route = routeEngine.getShortestRoute(warehouseNode, nextOrder.destination);
    if (!route.pathFound) {
        std::cout << "[Dispatch Engine] Could not calculate valid route for " << nextOrder.id << ".\n";
        return false;
    }

    // Execute dispatch mutation
    fleetManager.updateOrderStatus(nextOrder.id, OrderStatus::DISPATCHED);
    fleetManager.updateVehicleStatus(suitableVehicle.id, VehicleStatus::IN_TRANSIT, nextOrder.id);

    // Create history record
    DispatchRecord record(nextOrder.id, suitableVehicle.id, route.pathString, route.totalDistance, "2026-09-29 23:42");
    
    // Log to Linked List & Push to Undo Stack
    historyLog.append(record);
    undoStack.push(record);

    std::cout << "\n=====================================================\n";
    std::cout << "              DISPATCH EXECUTED                      \n";
    std::cout << "=====================================================\n";
    std::cout << "  Order ID:    " << nextOrder.id << "\n";
    std::cout << "  Vehicle:     " << suitableVehicle.id << " (" << suitableVehicle.type << ")\n";
    std::cout << "  Destination: " << nextOrder.destination << "\n";
    std::cout << "  Route:       " << route.pathString << "\n";
    std::cout << "  Distance:    " << route.totalDistance << " km\n";
    std::cout << "=====================================================\n\n";

    return true;
}

bool DispatchHistoryEngine::undoLastDispatch() {
    if (undoStack.isEmpty()) {
        std::cout << "[Undo System] No actions available to undo.\n";
        return false;
    }

    DispatchRecord lastAction = undoStack.pop();

    // Revert status
    fleetManager.updateOrderStatus(lastAction.orderId, OrderStatus::PENDING);
    fleetManager.updateVehicleStatus(lastAction.vehicleId, VehicleStatus::AVAILABLE, "");

    // Re-enqueue order into Priority Queue
    Order order;
    if (fleetManager.getOrder(lastAction.orderId, order)) {
        fleetManager.getPendingQueue().insert(order, static_cast<int>(order.priority));
    }

    std::cout << "[Undo System] Successfully reversed dispatch for Order " 
              << lastAction.orderId << " (Vehicle " << lastAction.vehicleId << " is now AVAILABLE).\n";

    return true;
}

void DispatchHistoryEngine::displayHistory() const {
    std::cout << "--- Chronological Dispatch History Logs ---\n";
    int count = 1;
    historyLog.traverse([&count](const DispatchRecord& rec) {
        std::cout << "  " << count++ << ". Order [" << rec.orderId << "] via Vehicle [" 
                  << rec.vehicleId << "] | Route: " << rec.routePath 
                  << " | Dist: " << rec.distance << " km\n";
    });
}
