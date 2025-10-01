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

/*
 * ProcessOrders.h
 *
 *  Created on: Mar 17, 2013
 *      Author: hloi
 */

#ifndef PROCESSORDERS_H_
#define PROCESSORDERS_H_

#include <stack>
#include <queue>
#include "Inventory.h"
#include "Order.h"

class ProcessOrders
{
public:

    /** Process new Shipment
     @param q Quantity of widgets in shipment
     @param c Cost of the widgets in shipment
     Also process any un-filled orders in the orders_to_be_filled stack
     @return total amount that were processed from orders_to_be_filled stack
     */
    double process_shipment(int q, double c);  // process shipments arrive; return total shipment
    /** Process new Order
     @param q Quantity of widgets in shipment
     @return total amount that were processed from orders_to_be_filled stack
     */
    double process_order(int q);                // process orders

//	void do_shipment_arrived();					// get inputs from user when the shipments arrive
//	void do_order_arrived();					// get inputs from user when the orders arrive

private:

    std::stack<Inventory> Inventory_on_hand;	// keep track of inventory on hand
    std::queue<Order> orders_to_be_filled;		// keep track of orders

};

#endif /* PROCESSORDERS_H_ */

