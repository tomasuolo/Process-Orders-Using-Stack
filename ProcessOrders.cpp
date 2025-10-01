// Copyright 2024

/*
 * This class/file works with the inventory and orders class.
 * we use the process shipment function to add
 * to our stack and hold inventory and costs of the
 * inventory. the process order function, processes orders we
 * received and removes from the stack if there are
 * available inventories. otherwise it leaves them at
 * pending until we can fulfill the orders. it also calculates the
 * cost of the orders that have been fulfilled, removing from the
 * top of the stack.
 */

#include "ProcessOrders.h"
#include <iostream>

double ProcessOrders::process_shipment(int q, double c) {
    std::cout << "Process inventory: " << q << "\n \n";
    double totalProcessed = 0;
    Inventory newShipment(q, c);

    // first we want to process any orders that need to be fulfilled
    while (!orders_to_be_filled.empty() && newShipment.get_quantity() > 0) {
        Order currentOrder = orders_to_be_filled.front();
        orders_to_be_filled.pop();
        int needed = currentOrder.get_quantity();
        int available = newShipment.get_quantity();

        if (available >= needed) {
            // if the order can be fully filled
            std::cout << "Processed " << needed << " items from most recent order;\n";
            std::cout << "Order processed completely and removed from stack.\n";
            std::cout << "Cost:" << c << "\n";
            std::cout << "Selling price: " << c * 1.5 << "\n";
            std::cout << "total order: " << needed * c * 1.5 << "\n" << "\n";
            newShipment.set_quantity(available - needed);
            totalProcessed += needed * c * 1.5;
        } else {
            // only partially fill the order
            std::cout << "Processed " << available << " items for order, obtained from most recent shipment;\n";
            currentOrder.set_quantity(needed - available);
            orders_to_be_filled.push(currentOrder); // Re-push the partially filled order
            newShipment.set_quantity(0);
            std::cout << "Cost:" << c << "\n";
            std::cout << "Selling price: " << c * 1.5 << "\n";
            std::cout << "total order: " << available * c * 1.5 << "\n" << "\n";
            totalProcessed += available * c * 1.5;
        }
    }

    // If there's remaining inventory, push it to the inventory stack
    if (newShipment.get_quantity() > 0) {
        Inventory_on_hand.push(newShipment);
        std::cout << newShipment.get_quantity() << " items in shipment;\n";
        std::cout << "shipment pushed into stack.\n";
        std::cout << "Items cost $" << c << "\n";
    }

    std::cout << "Finished processing new Inventory.\n";
    return totalProcessed;
}

double ProcessOrders::process_order(int q) {
    std::cout << "Process order " << q << "\n";
    double totalCost = 0;
    Order newOrder(q);

    while (!Inventory_on_hand.empty() && newOrder.get_quantity() > 0) {
        Inventory currentInventory = Inventory_on_hand.top();
        Inventory_on_hand.pop();
        int available = currentInventory.get_quantity();
        int needed = newOrder.get_quantity();

        if (available >= needed) {
            // here we are completing the order
            std::cout << "Processed " << needed << " items for order, obtained from most recent shipment;\n";
            std::cout << "no more items in shipment, removed from stack.\n";
            currentInventory.set_quantity(available - needed);
            std::cout << "Cost: " << currentInventory.get_cost() << " Selling price: " << currentInventory.get_cost() * 1.5 << "\n";
            std::cout << "total order: " << (totalCost + needed * currentInventory.get_cost() * 1.5) << "\n \n";
            totalCost += needed * currentInventory.get_cost() * 1.5;
            if (currentInventory.get_quantity() > 0) {
                Inventory_on_hand.push(currentInventory);
            }
            newOrder.set_quantity(0); // Order is fully met/complete
        } else {
            // for partially filling the order
            std::cout << "Processed " << available << " items for order, obtained from most recent shipment;\n";
            std::cout << "no more items in shipment, removed from stack.\n";
            newOrder.set_quantity(needed - available);
            std::cout << "Cost: " << currentInventory.get_cost() << " Selling price: " << currentInventory.get_cost() * 1.5 << "\n";
            std::cout << "total order: " << (totalCost + available * currentInventory.get_cost() * 1.5) << "\n \n";
            totalCost += available * currentInventory.get_cost() * 1.5;
        }
    }

    if (newOrder.get_quantity() > 0) {
        // If the order is not completely filled, push it to the orders queue
        orders_to_be_filled.push(newOrder);
    }

    std::cout << "Finished processing new Order.\n";
    return totalCost;
}
