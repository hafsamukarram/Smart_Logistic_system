#include <iostream>
#include "../include/OrderFleetManager.hpp"

OrderFleetManager::OrderFleetManager() {}
OrderFleetManager::~OrderFleetManager() {}

bool OrderFleetManager::createOrder(const Order& order) {
    Order temp;
    if (orderTable.search(order.id, temp)) {
        return false; // Order ID already exists
    }
    orderTable.insert(order.id, order);
    int priorityVal = static_cast<int>(order.priority);
    pendingQueue.insert(order, priorityVal);
    return true;
}

bool OrderFleetManager::cancelOrder(const std::string& orderId) {
    Order order;
    if (!orderTable.search(orderId, order)) return false;
    
    order.status = OrderStatus::CANCELLED;
    orderTable.insert(orderId, order);
    return true;
}

bool OrderFleetManager::getOrder(const std::string& orderId, Order& outOrder) const {
    return orderTable.search(orderId, outOrder);
}

void OrderFleetManager::updateOrderStatus(const std::string& orderId, OrderStatus status) {
    Order order;
    if (orderTable.search(orderId, order)) {
        order.status = status;
        orderTable.insert(orderId, order);
    }
}

bool OrderFleetManager::registerVehicle(const Vehicle& vehicle) {
    Vehicle temp;
    if (fleetTable.search(vehicle.id, temp)) {
        return false;
    }
    fleetTable.insert(vehicle.id, vehicle);
    return true;
}

bool OrderFleetManager::getVehicle(const std::string& vehicleId, Vehicle& outVehicle) const {
    return fleetTable.search(vehicleId, outVehicle);
}

void OrderFleetManager::updateVehicleStatus(const std::string& vehicleId, VehicleStatus status, const std::string& assignedOrderId) {
    Vehicle vehicle;
    if (fleetTable.search(vehicleId, vehicle)) {
        vehicle.status = status;
        vehicle.assignedOrderId = assignedOrderId;
        fleetTable.insert(vehicleId, vehicle);
    }
}

bool OrderFleetManager::findAvailableVehicle(double requiredCapacity, Vehicle& outVehicle) const {
    bool found = false;
    double bestCap = 1e9;
    Vehicle bestVehicle;

    fleetTable.traverse([requiredCapacity, &found, &bestCap, &bestVehicle](const std::string& key, const Vehicle& v) {
        if (v.status == VehicleStatus::AVAILABLE && v.capacity >= requiredCapacity) {
            if (v.capacity < bestCap) {
                bestCap = v.capacity;
                bestVehicle = v;
                found = true;
            }
        }
    });

    if (found) {
        outVehicle = bestVehicle;
    }
    return found;
}

void OrderFleetManager::displayPendingOrders() const {
    std::cout << "--- Registered Orders in Hash Table ---\n";
    orderTable.traverse([](const std::string& id, const Order& o) {
        std::string pStr = (o.priority == PriorityLevel::EXPRESS) ? "EXPRESS" : "REGULAR";
        std::string sStr = (o.status == OrderStatus::PENDING) ? "PENDING" : (o.status == OrderStatus::DISPATCHED ? "DISPATCHED" : "CANCELLED");
        std::cout << "  Order [" << id << "] -> Weight: " << o.weight << "kg | Dest: " << o.destination 
                  << " | Priority: " << pStr << " | Status: " << sStr << "\n";
    });
}

void OrderFleetManager::displayFleetStatus() const {
    std::cout << "--- Fleet Registry & Status ---\n";
    fleetTable.traverse([](const std::string& id, const Vehicle& v) {
        std::string sStr = (v.status == VehicleStatus::AVAILABLE) ? "AVAILABLE" : (v.status == VehicleStatus::IN_TRANSIT ? "IN-TRANSIT" : "MAINTENANCE");
        std::cout << "  Vehicle [" << id << "] (" << v.type << ") -> Cap: " << v.capacity 
                  << "kg | Status: " << sStr << " | Assigned Order: " 
                  << (v.assignedOrderId.empty() ? "None" : v.assignedOrderId) << "\n";
    });
}