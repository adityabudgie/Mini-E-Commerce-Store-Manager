#pragma once

// Represents a finalized order
class Order {
public:
    int orderId;
    double totalAmount;

    // Time Complexity: O(1)
    Order(int id = 0, double amount = 0.0);
};

// Node for the manual Queue implementation
class QueueNode {
public:
    Order order;
    QueueNode* next;

    // Time Complexity: O(1)
    QueueNode(Order o);
};

// Order Processing Queue
// Uses a Queue (FIFO - First In First Out) to process orders fairly in the order they were placed
class OrderQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int nextOrderId;

public:
    // Time Complexity: O(1)
    OrderQueue();

    // Time Complexity: O(n) cleanup
    ~OrderQueue();

    // Time Complexity: O(1)
    void enqueue(double totalAmount);

    // Time Complexity: O(1)
    void dequeue();

    // Time Complexity: O(n)
    void displayPendingOrders();

    // Time Complexity: O(1)
    bool isEmpty();
};