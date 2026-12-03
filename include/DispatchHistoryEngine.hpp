#ifndef DISPATCHHISTORYENGINE_HPP
#define DISPATCHHISTORYENGINE_HPP

#include "OrderFleetManager.hpp"
#include "RouteEngine.hpp"
#include "LinkedList.hpp"
#include "Stack.hpp"

class DispatchHistoryEngine {
private:
    OrderFleetManager& fleetManager;
    RouteEngine& routeEngine;
    LinkedList<DispatchRecord> historyLog;
    Stack<DispatchRecord> undoStack;

public:
    DispatchHistoryEngine(OrderFleetManager& ofm, RouteEngine& re);
    ~DispatchHistoryEngine();

    bool processNextDispatch(const std::string& warehouseNode = "Warehouse");
    bool undoLastDispatch();

    void displayHistory() const;
    const LinkedList<DispatchRecord>& getHistoryLog() const { return historyLog; }
};

#endif