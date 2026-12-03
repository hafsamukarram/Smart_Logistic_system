#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <string>

// Forward declaration
class OrderFleetManager;

class FileManager {
public:
    static void saveOrders(OrderFleetManager& manager, const std::string& filename = "data/orders.csv");
    static void saveVehicles(OrderFleetManager& manager, const std::string& filename = "data/vehicles.csv");
    static void loadOrders(OrderFleetManager& manager, const std::string& filename = "data/orders.csv");
    static void loadVehicles(OrderFleetManager& manager, const std::string& filename = "data/vehicles.csv");
};

#endif