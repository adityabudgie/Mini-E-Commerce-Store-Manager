#pragma once
#include <string>

// Specifies the operation type for Undo
enum class OperationType { ADD, REMOVE };

// Node for the manual Stack implementation (Linked List based)
class StackNode {
public:
    OperationType operation;
    int productId;
    std::string productName;
    int quantity;
    double price;
    StackNode* next;

    // Time Complexity: O(1)
    StackNode(OperationType op, int id, std::string name, int qty, double p);
};

// Undo stack to keep track of user actions
// Uses a Stack (LIFO - Last In First Out) because "Undo" reverses the most recent action
class UndoStack {
private:
    StackNode* top;

public:
    // Time Complexity: O(1)
    UndoStack();
    
    // Time Complexity: O(n) memory cleanup
    ~UndoStack();

    // Time Complexity: O(1)
    void push(OperationType op, int id, std::string name, int qty, double price);

    // Time Complexity: O(1)
    StackNode* pop();

    // Time Complexity: O(1)
    bool isEmpty();
};