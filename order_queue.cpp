#include "order_queue.h"
#include <iostream>

// Time Complexity: O(1)
Order::Order(int id, double amount) : orderId(id), totalAmount(amount) {}

// Time Complexity: O(1)
QueueNode::QueueNode(Order o) : order(o), next(nullptr) {}

// Time Complexity: O(1)
OrderQueue::OrderQueue() : front(nullptr), rear(nullptr), nextOrderId(1001) {}

// Time Complexity: O(n)
OrderQueue::~OrderQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// Time Complexity: O(1)
void OrderQueue::enqueue(double totalAmount) {
    Order newOrder(nextOrderId++, totalAmount);
    QueueNode* newNode = new QueueNode(newOrder);

    if (rear == nullptr) { // Queue is empty
        front = rear = newNode;
        return;
    }
    
    // Add to the end of the queue
    rear->next = newNode;
    rear = newNode;
}

// Time Complexity: O(1)
void OrderQueue::dequeue() {
    if (isEmpty()) {
        std::cout << "No pending orders to process.\n";
        return;
    }

    QueueNode* temp = front;
    front = front->next;

    // If front becomes null, queue is empty, so rear must also be null
    if (front == nullptr) {
        rear = nullptr;
    }

    std::cout << "Processed Order ID: " << temp->order.orderId 
              << " for $" << temp->order.totalAmount << "\n";
    delete temp;
}

// Time Complexity: O(n)
void OrderQueue::displayPendingOrders() {
    if (isEmpty()) {
        std::cout << "No pending orders.\n";
        return;
    }

    std::cout << "\n--- Pending Orders ---\n";
    QueueNode* temp = front;
    while (temp != nullptr) {
        std::cout << "Order ID: " << temp->order.orderId 
                  << " | Total: $" << temp->order.totalAmount << "\n";
        temp = temp->next;
    }
}

// Time Complexity: O(1)
bool OrderQueue::isEmpty() {
    return front == nullptr;
}