#include <iostream>
#include <string>
#include <limits>
#include "../include/OrderFleetManager.hpp"
#include "../include/RouteEngine.hpp"
#include "../include/DispatchHistoryEngine.hpp"
#include "../include/FileManager.hpp"

void displayMenu() {
    std::cout << "\n=======================================================\n";
    std::cout << "      SMART LOGISTICS & ROUTE OPTIMIZATION ENGINE      \n";
    std::cout << "=======================================================\n";
    std::cout << "  [1]  Register New Vehicle\n";
    std::cout << "  [2]  Create New Delivery Order\n";
    std::cout << "  [3]  Add Road Segment (Graph Edge)\n";
    std::cout << "  [4]  Process Priority Dispatch (Min-Heap + Dijkstra)\n";
    std::cout << "  [5]  Undo Last Dispatch Operation\n";
    std::cout << "  [6]  View Road Network Map\n";
    std::cout << "  [7]  View Registered Orders\n";
    std::cout << "  [8]  View Fleet Status\n";
    std::cout << "  [9]  View Chronological Dispatch History\n";
    std::cout << "  [10] Save Session Data\n";
    std::cout << "  [11] Load Session Data\n";
    std::cout << "  [0]  Exit Application\n";
    std::cout << "=======================================================\n";
    std::cout << "Enter your choice: ";
}

void initializeSampleData(OrderFleetManager& fleetManager, RouteEngine& routeEngine) {
    // Default Karachi Road Network Graph
    routeEngine.addRoadSegment("Warehouse", "Gulshan-e-Iqbal", 8.5);
    routeEngine.addRoadSegment("Warehouse", "Saddar", 6.0);
    routeEngine.addRoadSegment("Gulshan-e-Iqbal", "PECHS", 5.0);
    routeEngine.addRoadSegment("Saddar", "PECHS", 4.0);
    routeEngine.addRoadSegment("Saddar", "Clifton", 7.0);
    routeEngine.addRoadSegment("PECHS", "Clifton", 3.5);
    routeEngine.addRoadSegment("Clifton", "DHA Phase 6", 4.5);

    // Default Fleet
    fleetManager.registerVehicle(Vehicle("V-101", 15.0, "Cargo Bike"));
    fleetManager.registerVehicle(Vehicle("V-102", 300.0, "Delivery Van"));
    fleetManager.registerVehicle(Vehicle("V-103", 1000.0, "Heavy Truck"));

    // Default Sample Orders
    fleetManager.createOrder(Order("ORD-001", 10.0, "DHA Phase 6", PriorityLevel::REGULAR, "2026-09-29 23:45"));
    fleetManager.createOrder(Order("ORD-002", 250.0, "Clifton", PriorityLevel::EXPRESS, "2026-09-29 23:45"));
    fleetManager.createOrder(Order("ORD-003", 5.0, "Gulshan-e-Iqbal", PriorityLevel::REGULAR, "2026-09-29 23:45"));
}

int main() {
    OrderFleetManager fleetManager;
    RouteEngine routeEngine;
    DispatchHistoryEngine dispatchEngine(fleetManager, routeEngine);

    initializeSampleData(fleetManager, routeEngine);

    int choice = -1;
    while (choice != 0) {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nInvalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                std::string id, type;
                double cap;
                std::cout << "Enter Vehicle ID: ";
                std::cin >> id;
                std::cout << "Enter Vehicle Capacity (kg): ";
                std::cin >> cap;
                std::cout << "Enter Vehicle Type (e.g., Bike, Van, Truck): ";
                std::cin >> type;

                if (fleetManager.registerVehicle(Vehicle(id, cap, type))) {
                    std::cout << "Vehicle " << id << " successfully registered!\n";
                } else {
                    std::cout << "Error: Vehicle ID already exists.\n";
                }
                break;
            }
            case 2: {
                std::string id, dest;
                double weight;
                int prioChoice;
                std::cout << "Enter Order ID: ";
                std::cin >> id;
                std::cout << "Enter Weight (kg): ";
                std::cin >> weight;
                std::cout << "Enter Destination Location: ";
                std::cin >> dest;
                std::cout << "Select Priority Level (1 = Regular, 2 = Express): ";
                std::cin >> prioChoice;

                PriorityLevel p = (prioChoice == 2) ? PriorityLevel::EXPRESS : PriorityLevel::REGULAR;
                if (fleetManager.createOrder(Order(id, weight, dest, p, "2026-09-29 23:45"))) {
                    std::cout << "Order " << id << " added to Priority Queue successfully!\n";
                } else {
                    std::cout << "Error: Order ID already exists.\n";
                }
                break;
            }
            case 3: {
                std::string src, dest;
                double dist;
                std::cout << "Enter Source Location: ";
                std::cin >> src;
                std::cout << "Enter Destination Location: ";
                std::cin >> dest;
                std::cout << "Enter Distance (km): ";
                std::cin >> dist;

                routeEngine.addRoadSegment(src, dest, dist);
                std::cout << "Road segment [" << src << " <-> " << dest << "] added to Network Graph.\n";
                break;
            }
            case 4:
                dispatchEngine.processNextDispatch("Warehouse");
                break;
            case 5:
                dispatchEngine.undoLastDispatch();
                break;
            case 6:
                routeEngine.displayMap();
                break;
            case 7:
                fleetManager.displayPendingOrders();
                break;
            case 8:
                fleetManager.displayFleetStatus();
                break;
            case 9:
                dispatchEngine.displayHistory();
                break;
            case 10:
                FileManager::saveOrders(fleetManager);
                FileManager::saveVehicles(fleetManager);
                std::cout << "Session data saved to 'data/orders.csv' and 'data/vehicles.csv'.\n";
                break;
            case 11:
                FileManager::loadOrders(fleetManager);
                FileManager::loadVehicles(fleetManager);
                std::cout << "Session data loaded successfully.\n";
                break;
            case 0:
                std::cout << "\nExiting Smart Logistics System. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid selection. Try again.\n";
                break;
        }
    }

    return 0;
}