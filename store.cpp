#include "store.h"
#include <iostream>
#include <limits>
#include <iomanip>

// Helper to clear input buffer when user enters bad data
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Time Complexity: O(log n) because it uses binary search internally
void Store::addProductToCart() {
    int id, qty;
    std::cout << "Enter Product ID: ";
    std::cin >> id;

    Product* p = inventory.searchByID(id);
    if (p == nullptr) {
        std::cout << "Product Not Found!\n";
        return;
    }

    std::cout << "Enter Quantity: ";
    std::cin >> qty;

    if (qty <= 0) {
        std::cout << "Invalid quantity.\n";
        return;
    }

    if (p->availableQuantity >= qty) {
        // Add to cart and reduce inventory stock
        cart.addItem(p->id, p->name, qty, p->price);
        p->availableQuantity -= qty;
        
        // Push this action to the Undo Stack
        undoStack.push(OperationType::ADD, p->id, p->name, qty, p->price);
        std::cout << "Added to cart successfully.\n";
    } else {
        std::cout << "Insufficient stock! Only " << p->availableQuantity << " available.\n";
    }
}

// Time Complexity: O(n) because it traverses the cart
void Store::removeProductFromCart() {
    int id, qty;
    std::cout << "Enter Product ID to remove: ";
    std::cin >> id;
    std::cout << "Enter Quantity to remove: ";
    std::cin >> qty;

    if (qty <= 0) return;

    // Remove from cart (cart logic will handle if it doesn't exist)
    cart.removeItem(id, qty);
    
    // Restore inventory stock
    Product* p = inventory.searchByID(id);
    if (p != nullptr) {
        p->availableQuantity += qty;
        // Record on Undo Stack
        undoStack.push(OperationType::REMOVE, p->id, p->name, qty, p->price);
        std::cout << "Removed from cart successfully.\n";
    }
}

// Time Complexity: O(n) primarily due to cart traversal during reversal
void Store::undoLastOperation() {
    StackNode* lastAction = undoStack.pop();
    
    if (lastAction == nullptr) {
        std::cout << "Nothing to undo!\n";
        return;
    }

    Product* p = inventory.searchByID(lastAction->productId);

    if (lastAction->operation == OperationType::ADD) {
        // Reverse an ADD: Remove from cart, restore inventory
        std::cout << "Undoing ADD operation for " << lastAction->productName << "...\n";
        cart.removeItem(lastAction->productId, lastAction->quantity);
        if (p != nullptr) p->availableQuantity += lastAction->quantity;
    } 
    else if (lastAction->operation == OperationType::REMOVE) {
        // Reverse a REMOVE: Add back to cart, deduct from inventory
        std::cout << "Undoing REMOVE operation for " << lastAction->productName << "...\n";
        cart.addItem(lastAction->productId, lastAction->productName, lastAction->quantity, lastAction->price);
        if (p != nullptr) p->availableQuantity -= lastAction->quantity;
    }

    delete lastAction; // Free stack node memory
}

// Time Complexity: O(n) to calculate total and print invoice
void Store::checkout() {
    double total = cart.calculateTotal();
    if (total == 0.0) {
        std::cout << "Cart is empty. Cannot checkout.\n";
        return;
    }

    displayInvoice();
    
    // Enqueue order and clear cart
    orderQueue.enqueue(total);
    cart.clearCart();
    
    // Clear undo history since cart is now checked out
    while(!undoStack.isEmpty()) {
        delete undoStack.pop();
    }

    std::cout << "\nCheckout complete. Order added to processing queue.\n";
}

// Time Complexity: O(n)
void Store::displayInvoice() {
    std::cout << "\n================ INVOICE ================\n";
    std::cout << std::left << std::setw(20) << "Product" 
              << std::setw(10) << "Qty" 
              << std::setw(10) << "Price" 
              << "Total\n";
    std::cout << "-----------------------------------------\n";
    
    CartNode* temp = cart.getHead();
    while (temp != nullptr) {
        std::cout << std::left << std::setw(20) << temp->productName 
                  << std::setw(10) << temp->quantity 
                  << "$" << std::setw(9) << temp->price 
                  << "$" << (temp->price * temp->quantity) << "\n";
        temp = temp->next;
    }
    std::cout << "-----------------------------------------\n";
    std::cout << "GRAND TOTAL: $" << cart.calculateTotal() << "\n";
    std::cout << "=========================================\n";
}

// Main Menu Loop
// Time Complexity: O(1) per iteration (depends on user choice)
void Store::run() {
    int choice = 0;

    while (choice != 11) {
        std::cout << "\n=== Mini E-Commerce Store Manager ===\n";
        std::cout << "1. Display Products\n";
        std::cout << "2. Search Product by ID\n";
        std::cout << "3. Search Product by Name\n";
        std::cout << "4. Add Product to Cart\n";
        std::cout << "5. Remove Product from Cart\n";
        std::cout << "6. Display Cart\n";
        std::cout << "7. Undo Last Operation\n";
        std::cout << "8. Checkout\n";
        std::cout << "9. Display Pending Orders\n";
        std::cout << "10. Process Next Order\n";
        std::cout << "11. Exit\n";
        std::cout << "Enter choice: ";
        
        if (!(std::cin >> choice)) {
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                inventory.displayProducts();
                break;
            case 2: {
                int id;
                std::cout << "Enter Product ID: ";
                std::cin >> id;
                Product* p = inventory.searchByID(id); // O(log n)
                if (p) std::cout << "Found: " << p->name << " - $" << p->price << "\n";
                else std::cout << "Product Not Found.\n";
                break;
            }
            case 3: {
                std::string name;
                std::cout << "Enter Product Name: ";
                std::cin >> name;
                Product* p = inventory.searchByName(name); // O(n)
                if (p) std::cout << "Found: ID " << p->id << " - $" << p->price << "\n";
                else std::cout << "Product Not Found.\n";
                break;
            }
            case 4:
                addProductToCart();
                break;
            case 5:
                removeProductFromCart();
                break;
            case 6:
                cart.displayCart();
                break;
            case 7:
                undoLastOperation();
                break;
            case 8:
                checkout();
                break;
            case 9:
                orderQueue.displayPendingOrders();
                break;
            case 10:
                orderQueue.dequeue();
                break;
            case 11:
                std::cout << "Exiting Store Manager. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
}