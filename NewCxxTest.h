// Copyright 2024

#ifndef NEWCXXTEST_H
#define NEWCXXTEST_H

#include <cxxtest/TestSuite.h>
//Include your classes header file(s) below and uncomment.
//#include "myClass.h"
#include "Inventory.h"
#include "Order.h"
#include "ProcessOrders.h"
#include <iostream>
class newCxxTest : public CxxTest::TestSuite {
public:


    // I am testing the running examples from the HW instructions,
    // but with different values
    void testingRunningExamples() {
        ProcessOrders po;

        po.process_order(4);
        std::cout << std::endl;

        double result1 = po.process_shipment(6, 13.5);
        TS_ASSERT_EQUALS(result1, 4 * 13.5 * 1.5);
        std::cout << std::endl;

        po.process_shipment(3, 11.0);
        std::cout << std::endl;

        po.process_shipment(9, 15.5);
        std::cout << std::endl;

        po.process_shipment(6, 7.5);
        std::cout << std::endl;

        double result2 = po.process_order(19);
        TS_ASSERT_EQUALS(result2, ((6 * 7.5 * 1.5) + (9 * 15.5 * 1.5) + (3 * 11.0 * 1.5) + (1 * 13.5 * 1.5)));
        std::cout << std::endl;

        double result3 = po.process_order(2);
        TS_ASSERT_EQUALS(result3, 1 * 13.5 * 1.5);
        std::cout << std::endl;

        double result4 = po.process_shipment(3, 2);
        TS_ASSERT_EQUALS(result4, 1 * 2 * 1.5);
        std::cout << std::endl;

        double result5 = po.process_order(7);
        TS_ASSERT_EQUALS(result5, 2 * 2 * 1.5);
        std::cout << std::endl;

        double result6 = po.process_shipment(7, 2.5);
        TS_ASSERT_EQUALS(result6, 5 * 2.5 * 1.5);
        std::cout << std::endl;

    }

    //Inventory class
    void testInventoryGetterAndSetter() {
        Inventory Inv (7, 2.5);
        Inv.set_quantity(6);
        TS_ASSERT_EQUALS(Inv.get_quantity(), 6);
        TS_ASSERT_EQUALS(Inv.get_cost(), 2.5);
    }

    // Order class
    void testOrderGetter() {
        Order ord (5);
        ord.set_quantity(7);
        TS_ASSERT_EQUALS(ord.get_quantity(), 7);
    }

    void testProcessShipmentNoOrders() {
        ProcessOrders po;
        double result = po.process_shipment(100, 10.0);
        TS_ASSERT_EQUALS(result, 0.0);
    }

    void testProcessShipmentWithOrdersToFill() {
        ProcessOrders po;
        po.process_order(50);
        double result = po.process_shipment(100, 10.0);
        TS_ASSERT_EQUALS(result, 50 * 10.0 * 1.5);
    }

    void testProcessShipmentWithPendingOrdersToPartiallyFill() {
        ProcessOrders po;
        po.process_order(150);
        double result = po.process_shipment(100, 10.0);
        TS_ASSERT_EQUALS(result, 100 * 10.0 * 1.5);
    }

    void testProcessOrderEnoughInventory() {
        ProcessOrders po;
        po.process_shipment(100, 10.0);
        double result = po.process_order(50);
        TS_ASSERT_EQUALS(result, 50 * 10.0 * 1.5);
    }

    void testProcessOrderInsufficientInventory() {
        ProcessOrders po;
        po.process_shipment(30, 10.0);
        double result = po.process_order(50);
        TS_ASSERT_EQUALS(result, 30 * 10.0 * 1.5);
    }

    void testProcessOrderNoInventory() {
        ProcessOrders po;
        double result = po.process_order(50);
        TS_ASSERT_EQUALS(result, 0.0);
    }

};

#endif //CH5HW_NEWCXXTEST_H

