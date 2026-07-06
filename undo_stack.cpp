#include "undo_stack.h"

// Time Complexity: O(1)
StackNode::StackNode(OperationType op, int id, std::string name, int qty, double p) {
    operation = op;
    productId = id;
    productName = name;
    quantity = qty;
    price = p;
    next = nullptr;
}

// Time Complexity: O(1)
UndoStack::UndoStack() : top(nullptr) {}

// Time Complexity: O(n)
UndoStack::~UndoStack() {
    while (!isEmpty()) {
        StackNode* temp = pop();
        delete temp;
    }
}

// Time Complexity: O(1)
void UndoStack::push(OperationType op, int id, std::string name, int qty, double price) {
    StackNode* newNode = new StackNode(op, id, name, qty, price);
    newNode->next = top;
    top = newNode;
}

// Time Complexity: O(1)
StackNode* UndoStack::pop() {
    if (isEmpty()) {
        return nullptr;
    }
    StackNode* temp = top;
    top = top->next;
    return temp; // Caller is responsible for deleting the node
}

// Time Complexity: O(1)
bool UndoStack::isEmpty() {
    return top == nullptr;
}