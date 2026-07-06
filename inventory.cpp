#include "inventory.h"
#include <iostream>
#include <iomanip>

// Time Complexity: O(1)
Inventory::Inventory() {
    size = 15;
    // Initializing 15 products, already sorted by ID
    products[0] = Product(101, "Laptop", 999.99, 10);
    products[1] = Product(102, "Mouse", 25.50, 50);
    products[2] = Product(103, "Keyboard", 45.00, 30);
    products[3] = Product(104, "Monitor", 150.00, 20);
    products[4] = Product(105, "Headphones", 80.00, 40);
    products[5] = Product(106, "Webcam", 60.00, 25);
    products[6] = Product(107, "Microphone", 120.00, 15);
    products[7] = Product(108, "USB_Hub", 15.00, 100);
    products[8] = Product(109, "External_HDD", 85.00, 35);
    products[9] = Product(110, "Flash_Drive", 12.00, 200);
    products[10] = Product(111, "Mousepad", 10.00, 80);
    products[11] = Product(112, "Router", 130.00, 12);
    products[12] = Product(113, "Ethernet_Cable", 8.00, 150);
    products[13] = Product(114, "Smartphone", 799.00, 25);
    products[14] = Product(115, "Tablet", 450.00, 18);
}

// Time Complexity: O(n)
void Inventory::displayProducts() {
    std::cout << "\n--- Store Inventory ---\n";
    std::cout << std::left << std::setw(5) << "ID" 
              << std::setw(20) << "Name" 
              << std::setw(10) << "Price($)" 
              << "Stock\n";
    std::cout << "--------------------------------------------\n";
    for (int i = 0; i < size; i++) {
        std::cout << std::left << std::setw(5) << products[i].id 
                  << std::setw(20) << products[i].name 
                  << std::setw(10) << products[i].price 
                  << products[i].availableQuantity << "\n";
    }
}

// Time Complexity: O(log n)
Product* Inventory::searchByID(int targetId) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (products[mid].id == targetId) {
            return &products[mid]; // Product found
        }
        if (products[mid].id < targetId) {
            left = mid + 1; // Search right half
        } else {
            right = mid - 1; // Search left half
        }
    }
    return nullptr; // Product Not Found
}

// Time Complexity: O(n)
Product* Inventory::searchByName(std::string targetName) {
    for (int i = 0; i < size; i++) {
        if (products[i].name == targetName) {
            return &products[i]; // Product found
        }
    }
    return nullptr; // Product Not Found
}