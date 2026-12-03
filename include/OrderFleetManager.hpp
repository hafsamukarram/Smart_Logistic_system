#ifndef ORDERFLEETMANAGER_HPP
#define ORDERFLEETMANAGER_HPP

#include <string>
#include "Models.hpp"
#include "HashTable.hpp"
#include "PriorityQueue.hpp"

class OrderFleetManager {
private:
    HashTable<std::string, Order> orderTable;
    HashTable<std::string, Vehicle> fleetTable;
    PriorityQueue<Order> pendingQueue;

public:
    OrderFleetManager();
    ~OrderFleetManager();

    bool createOrder(const Order& order);
    bool cancelOrder(const std::string& orderId);
    bool getOrder(const std::string& orderId, Order& outOrder) const;
    void updateOrderStatus(const std::string& orderId, OrderStatus status);

    bool registerVehicle(const Vehicle& vehicle);
    bool getVehicle(const std::string& vehicleId, Vehicle& outVehicle) const;
    void updateVehicleStatus(const std::string& vehicleId, VehicleStatus status, const std::string& assignedOrderId = "");

    PriorityQueue<Order>& getPendingQueue() { return pendingQueue; }
    HashTable<std::string, Vehicle>& getFleetTable() { return fleetTable; }
    HashTable<std::string, Order>& getOrderTable() { return orderTable; }

    bool findAvailableVehicle(double requiredCapacity, Vehicle& outVehicle) const;
    void displayPendingOrders() const;
    void displayFleetStatus() const;
};

#endif