#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

#include "order.h"
#include <memory>
#include <vector>

enum class Color { RED, BLACK };

class RedBlackTree {
private:
    struct Node {
        Order order;
        Color color;
        std::shared_ptr<Node> parent;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;
        
        Node(const Order& o) : order(o), color(Color::RED), 
                              parent(nullptr), left(nullptr), right(nullptr) {}
    };
    
    std::shared_ptr<Node> root;
    std::shared_ptr<Node> nil; // Sentinel node
    
    void leftRotate(std::shared_ptr<Node> x);
    void rightRotate(std::shared_ptr<Node> x);
    void insertFixup(std::shared_ptr<Node> z);
    void deleteFixup(std::shared_ptr<Node> x);
    void transplant(std::shared_ptr<Node> u, std::shared_ptr<Node> v);
    std::shared_ptr<Node> minimum(std::shared_ptr<Node> node) const;
    std::shared_ptr<Node> maximum(std::shared_ptr<Node> node) const;
    
    void inorderTraversal(std::shared_ptr<Node> node, std::vector<Order>& result) const;
    void printTreeHelper(std::shared_ptr<Node> node, int space) const;
    
public:
    RedBlackTree();
    ~RedBlackTree();
    
    // Core operations
    void insert(const Order& order);
    bool remove(const std::string& orderId);
    std::shared_ptr<Node> search(const std::string& orderId) const;
    
    // Utility functions
    bool isEmpty() const { return root == nil; }
    std::vector<Order> getAllOrders() const;
    std::vector<Order> getOrdersByPrice(double price) const;
    std::vector<Order> getOrdersByType(OrderType type) const;
    
    // For debugging
    void printTree() const;
    int getHeight() const;
    
private:
    int getHeightHelper(std::shared_ptr<Node> node) const;
};

#endif // RED_BLACK_TREE_H
