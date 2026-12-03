#ifndef MODELS_HPP
#define MODELS_HPP

#include <string>

enum class PriorityLevel {
    REGULAR = 1,
    EXPRESS = 10
};

enum class OrderStatus {
    PENDING,
    DISPATCHED,
    CANCELLED
};

enum class VehicleStatus {
    AVAILABLE,
    IN_TRANSIT,
    MAINTENANCE
};

struct Order {
    std::string id;
    double weight; // in kg
    std::string destination;
    PriorityLevel priority;
    OrderStatus status;
    std::string timestamp;

    Order() 
        : id(""), weight(0.0), destination(""), priority(PriorityLevel::REGULAR), 
          status(OrderStatus::PENDING), timestamp("") {}

    Order(const std::string& orderId, double w, const std::string& dest, PriorityLevel p, const std::string& timeStr)
        : id(orderId), weight(w), destination(dest), priority(p), 
          status(OrderStatus::PENDING), timestamp(timeStr) {}
};

struct Vehicle {
    std::string id;
    double capacity; // in kg
    std::string type;
    VehicleStatus status;
    std::string assignedOrderId;

    Vehicle() 
        : id(""), capacity(0.0), type(""), status(VehicleStatus::AVAILABLE), assignedOrderId("") {}

    Vehicle(const std::string& vId, double cap, const std::string& vType)
        : id(vId), capacity(cap), type(vType), status(VehicleStatus::AVAILABLE), assignedOrderId("") {}
};

struct DispatchRecord {
    std::string orderId;
    std::string vehicleId;
    std::string routePath;
    double distance;
    std::string timestamp;

    DispatchRecord() 
        : orderId(""), vehicleId(""), routePath(""), distance(0.0), timestamp("") {}

    DispatchRecord(const std::string& oId, const std::string& vId, const std::string& path, double dist, const std::string& timeStr)
        : orderId(oId), vehicleId(vId), routePath(path), distance(dist), timestamp(timeStr) {}
};

#endif