#include "shopping_cart.h"
#include <iostream>
#include <iomanip>

// Time Complexity: O(1)
CartNode::CartNode(int p_id, std::string p_name, int p_qty, double p_price) {
    productId = p_id;
    productName = p_name;
    quantity = p_qty;
    price = p_price;
    next = nullptr;
}

// Time Complexity: O(1)
ShoppingCart::ShoppingCart() : head(nullptr) {}

// Time Complexity: O(n)
ShoppingCart::~ShoppingCart() {
    clearCart();
}

// Time Complexity: O(n)
void ShoppingCart::addItem(int p_id, std::string p_name, int p_qty, double p_price) {
    // Check if item already exists in cart, just update quantity
    CartNode* temp = head;
    while (temp != nullptr) {
        if (temp->productId == p_id) {
            temp->quantity += p_qty;
            return;
        }
        temp = temp->next;
    }

    // Otherwise, create a new node and insert at head (O(1) insertion)
    CartNode* newNode = new CartNode(p_id, p_name, p_qty, p_price);
    newNode->next = head;
    head = newNode;
}

// Time Complexity: O(n)
void ShoppingCart::removeItem(int p_id, int p_qty) {
    CartNode* current = head;
    CartNode* previous = nullptr;

    while (current != nullptr && current->productId != p_id) {
        previous = current;
        current = current->next;
    }

    // If item not found
    if (current == nullptr) return; 

    // Decrease quantity
    current->quantity -= p_qty;

    // If quantity hits 0 or below, remove the node entirely
    if (current->quantity <= 0) {
        if (previous == nullptr) {
            head = current->next; // Removing head
        } else {
            previous->next = current->next; // Bypassing current
        }
        delete current; // Free memory
    }
}

// Time Complexity: O(n)
void ShoppingCart::displayCart() {
    if (head == nullptr) {
        std::cout << "Your shopping cart is empty.\n";
        return;
    }

    std::cout << "\n--- Shopping Cart ---\n";
    std::cout << std::left << std::setw(20) << "Product" 
              << std::setw(10) << "Quantity" 
              << "Price\n";
    std::cout << "--------------------------------------\n";

    CartNode* temp = head;
    while (temp != nullptr) {
        std::cout << std::left << std::setw(20) << temp->productName 
                  << std::setw(10) << temp->quantity 
                  << "$" << temp->price * temp->quantity << "\n";
        temp = temp->next;
    }
    std::cout << "Total: $" << calculateTotal() << "\n";
}

// Time Complexity: O(n)
double ShoppingCart::calculateTotal() {
    double total = 0.0;
    CartNode* temp = head;
    while (temp != nullptr) {
        total += (temp->price * temp->quantity);
        temp = temp->next;
    }
    return total;
}

// Time Complexity: O(n)
void ShoppingCart::clearCart() {
    CartNode* current = head;
    while (current != nullptr) {
        CartNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

// Time Complexity: O(1)
CartNode* ShoppingCart::getHead() const {
    return head;
}