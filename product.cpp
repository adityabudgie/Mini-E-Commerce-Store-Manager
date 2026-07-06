#include "product.h"

// Time Complexity: O(1)
Product::Product() : id(0), name(""), price(0.0), availableQuantity(0) {}

// Time Complexity: O(1)
Product::Product(int p_id, std::string p_name, double p_price, int p_quantity) {
    id = p_id;
    name = p_name;
    price = p_price;
    availableQuantity = p_quantity;
}