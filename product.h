#pragma once
#include <string>

// Represents a single product in the store
class Product {
public:
    int id;
    std::string name;
    double price;
    int availableQuantity;

    // Default constructor
    // Time Complexity: O(1)
    Product();

    // Parameterized constructor
    // Time Complexity: O(1)
    Product(int p_id, std::string p_name, double p_price, int p_quantity);
};