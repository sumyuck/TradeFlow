#ifndef FIBONACCI_HEAP_H
#define FIBONACCI_HEAP_H

#include "order.h"
#include <unordered_map>
#include <vector>
#include <memory>

class FibonacciHeap {
private:
    struct Node {
        Order order;
        std::shared_ptr<Node> parent;
        std::shared_ptr<Node> child;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;
        int degree;
        bool marked;
        
        Node(const Order& o) : order(o), parent(nullptr), child(nullptr),
                              left(nullptr), right(nullptr), degree(0), marked(false) {}
    };
    
    std::shared_ptr<Node> minNode;
    int size;
    std::unordered_map<std::string, std::shared_ptr<Node>> orderMap; // For O(1) lookup
    
    void consolidate();
    void link(std::shared_ptr<Node> y, std::shared_ptr<Node> x);
    void cut(std::shared_ptr<Node> x, std::shared_ptr<Node> y);
    void cascadingCut(std::shared_ptr<Node> y);
    void addToRootList(std::shared_ptr<Node> node);
    void removeFromRootList(std::shared_ptr<Node> node);
    
public:
    FibonacciHeap();
    ~FibonacciHeap();
    
    // Core operations
    void insert(const Order& order);
    Order extractMin();
    void decreaseKey(const std::string& orderId, double newPrice);
    void deleteOrder(const std::string& orderId);
    
    // Utility functions
    bool isEmpty() const { return minNode == nullptr; }
    int getSize() const { return size; }
    Order peekMin() const;
    bool contains(const std::string& orderId) const;
    std::vector<Order> getAllOrders() const;
    
    // For debugging
    void printHeap() const;
};

#endif // FIBONACCI_HEAP_H
