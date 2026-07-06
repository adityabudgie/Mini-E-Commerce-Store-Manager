#pragma once
#include <string>

// Node for the Singly Linked List used in Shopping Cart
class CartNode {
public:
    int productId;
    std::string productName;
    int quantity;
    double price;
    CartNode* next;

    // Time Complexity: O(1)
    CartNode(int p_id, std::string p_name, int p_qty, double p_price);
};

// Manages the user's shopping cart using a Singly Linked List
// Used because the cart size is dynamic and items can be frequently added/removed
class ShoppingCart {
private:
    CartNode* head;

public:
    // Time Complexity: O(1)
    ShoppingCart();
    
    // Time Complexity: O(n) to clean up memory
    ~ShoppingCart();

    // Time Complexity: O(1) if adding to head, O(n) if checking for duplicates
    void addItem(int p_id, std::string p_name, int p_qty, double p_price);

    // Time Complexity: O(n)
    void removeItem(int p_id, int p_qty);

    // Time Complexity: O(n)
    void displayCart();

    // Time Complexity: O(n)
    double calculateTotal();

    // Time Complexity: O(n)
    void clearCart();

    // Helper to get raw head for invoice generation
    CartNode* getHead() const; 
};