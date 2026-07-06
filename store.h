#pragma once
#include "inventory.h"
#include "shopping_cart.h"
#include "undo_stack.h"
#include "order_queue.h"

// The Store class ties all data structures together and manages the menu logic
class Store {
private:
    Inventory inventory;
    ShoppingCart cart;
    UndoStack undoStack;
    OrderQueue orderQueue;

    // Helper functions for menu actions
    void addProductToCart();
    void removeProductFromCart();
    void undoLastOperation();
    void checkout();
    void displayInvoice();

public:
    // Main loop for the console application
    void run();
};