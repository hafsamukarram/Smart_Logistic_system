#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/FileManager.hpp"
#include "../include/OrderFleetManager.hpp"
#include "../include/Models.hpp"

void FileManager::saveOrders(OrderFleetManager& manager, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "id,weight,destination,priority,status,timestamp\n";
    manager.getOrderTable().traverse([&file](const std::string& id, const Order& o) {
        file << o.id << "," << o.weight << "," << o.destination << ","
             << static_cast<int>(o.priority) << "," << static_cast<int>(o.status) << ","
             << o.timestamp << "\n";
    });
    file.close();
}

void FileManager::saveVehicles(OrderFleetManager& manager, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "id,capacity,type,status,assignedOrderId\n";
    manager.getFleetTable().traverse([&file](const std::string& id, const Vehicle& v) {
        file << v.id << "," << v.capacity << "," << v.type << ","
             << static_cast<int>(v.status) << "," << v.assignedOrderId << "\n";
    });
    file.close();
}

void FileManager::loadOrders(OrderFleetManager& manager, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    std::getline(file, line); // Skip header row

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id, weightStr, dest, priorityStr, statusStr, timestamp;

        std::getline(ss, id, ',');
        std::getline(ss, weightStr, ',');
        std::getline(ss, dest, ',');
        std::getline(ss, priorityStr, ',');
        std::getline(ss, statusStr, ',');
        std::getline(ss, timestamp, ',');

        if (!id.empty() && !weightStr.empty()) {
            double weight = std::stod(weightStr);
            int priorityInt = std::stoi(priorityStr);
            PriorityLevel priority = (priorityInt == 10) ? PriorityLevel::EXPRESS : PriorityLevel::REGULAR;

            Order order(id, weight, dest, priority, timestamp);
            order.status = static_cast<OrderStatus>(std::stoi(statusStr));
            manager.createOrder(order);
        }
    }
    file.close();
}

void FileManager::loadVehicles(OrderFleetManager& manager, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    std::getline(file, line); // Skip header row

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id, capStr, type, statusStr, assignedOrderId;

        std::getline(ss, id, ',');
        std::getline(ss, capStr, ',');
        std::getline(ss, type, ',');
        std::getline(ss, statusStr, ',');
        std::getline(ss, assignedOrderId, ',');

        if (!id.empty() && !capStr.empty()) {
            double cap = std::stod(capStr);
            Vehicle vehicle(id, cap, type);
            vehicle.status = static_cast<VehicleStatus>(std::stoi(statusStr));
            vehicle.assignedOrderId = assignedOrderId;
            manager.registerVehicle(vehicle);
        }
    }
    file.close();
}