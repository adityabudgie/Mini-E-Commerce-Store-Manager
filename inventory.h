#pragma once
#include "product.h"
#include <string>

// Manages the fixed-size array of products
// Uses an Array because the number of products is fixed and allows O(1) access
class Inventory {
private:
    Product products[15]; // Fixed-size array
    int size;

public:
    // Initializes the 15 sample products
    // Time Complexity: O(1)
    Inventory();

    // Displays all available products
    // Time Complexity: O(n) where n is the number of products
    void displayProducts();

    // Binary Search to find a product by ID (requires sorted array)
    // Time Complexity: O(log n)
    Product* searchByID(int targetId);

    // Linear Search to find a product by name
    // Time Complexity: O(n)
    Product* searchByName(std::string targetName);
};