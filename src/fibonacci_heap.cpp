#include "fibonacci_heap.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <limits>

FibonacciHeap::FibonacciHeap() : minNode(nullptr), size(0) {}

FibonacciHeap::~FibonacciHeap() {
    // Smart pointers will handle cleanup automatically
}

void FibonacciHeap::insert(const Order& order) {
    std::shared_ptr<Node> newNode = std::make_shared<Node>(order);
    
    if (minNode == nullptr) {
        minNode = newNode;
        newNode->left = newNode;
        newNode->right = newNode;
    } else {
        // Add to root list
        newNode->right = minNode;
        newNode->left = minNode->left;
        minNode->left->right = newNode;
        minNode->left = newNode;
        
        // Update min if necessary
        if (newNode->order < minNode->order) {
            minNode = newNode;
        }
    }
    
    orderMap[order.orderId] = newNode;
    size++;
}

Order FibonacciHeap::extractMin() {
    if (minNode == nullptr) {
        throw std::runtime_error("Heap is empty");
    }
    
    std::shared_ptr<Node> z = minNode;
    Order result = z->order;
    
    // Add children to root list
    if (z->child != nullptr) {
        std::shared_ptr<Node> child = z->child;
        do {
            std::shared_ptr<Node> nextChild = child->right;
            child->parent = nullptr;
            child->marked = false;
            addToRootList(child);
            child = nextChild;
        } while (child != z->child);
    }
    
    // Remove z from root list
    removeFromRootList(z);
    
    if (z == z->right) {
        minNode = nullptr;
    } else {
        minNode = z->right;
        consolidate();
    }
    
    orderMap.erase(z->order.orderId);
    size--;
    return result;
}

void FibonacciHeap::decreaseKey(const std::string& orderId, double newPrice) {
    auto it = orderMap.find(orderId);
    if (it == orderMap.end()) {
        throw std::runtime_error("Order not found");
    }
    
    std::shared_ptr<Node> x = it->second;
    if (newPrice > x->order.price) {
        throw std::runtime_error("New key is greater than current key");
    }
    
    x->order.price = newPrice;
    std::shared_ptr<Node> y = x->parent;
    
    if (y != nullptr && x->order < y->order) {
        cut(x, y);
        cascadingCut(y);
    }
    
    if (x->order < minNode->order) {
        minNode = x;
    }
}

void FibonacciHeap::deleteOrder(const std::string& orderId) {
    auto it = orderMap.find(orderId);
    if (it == orderMap.end()) {
        throw std::runtime_error("Order not found");
    }
    
    std::shared_ptr<Node> node = it->second;
    
    // Make it the minimum by setting price to negative infinity
    // Then extract it
    double oldPrice = node->order.price;
    node->order.price = std::numeric_limits<double>::lowest();
    
    if (node->parent != nullptr) {
        cut(node, node->parent);
        cascadingCut(node->parent);
    }
    
    if (node == minNode) {
        extractMin();
    } else {
        // Remove from root list and update orderMap
        removeFromRootList(node);
        orderMap.erase(orderId);
        size--;
    }
}

Order FibonacciHeap::peekMin() const {
    if (minNode == nullptr) {
        throw std::runtime_error("Heap is empty");
    }
    return minNode->order;
}

bool FibonacciHeap::contains(const std::string& orderId) const {
    return orderMap.find(orderId) != orderMap.end();
}

void FibonacciHeap::consolidate() {
    int maxDegree = static_cast<int>(std::log2(size)) + 1;
    std::vector<std::shared_ptr<Node>> A(maxDegree + 1, nullptr);
    
    std::shared_ptr<Node> w = minNode;
    std::vector<std::shared_ptr<Node>> rootList;
    
    // Collect all root nodes
    do {
        rootList.push_back(w);
        w = w->right;
    } while (w != minNode);
    
    for (auto& x : rootList) {
        int d = x->degree;
        while (A[d] != nullptr) {
            std::shared_ptr<Node> y = A[d];
            if (x->order > y->order) {
                std::swap(x, y);
            }
            link(y, x);
            A[d] = nullptr;
            d++;
        }
        A[d] = x;
    }
    
    minNode = nullptr;
    for (int i = 0; i <= maxDegree; i++) {
        if (A[i] != nullptr) {
            if (minNode == nullptr) {
                minNode = A[i];
                minNode->left = minNode;
                minNode->right = minNode;
            } else {
                addToRootList(A[i]);
                if (A[i]->order < minNode->order) {
                    minNode = A[i];
                }
            }
        }
    }
}

void FibonacciHeap::link(std::shared_ptr<Node> y, std::shared_ptr<Node> x) {
    removeFromRootList(y);
    
    y->parent = x;
    if (x->child == nullptr) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->right = x->child;
        y->left = x->child->left;
        x->child->left->right = y;
        x->child->left = y;
    }
    
    x->degree++;
    y->marked = false;
}

void FibonacciHeap::cut(std::shared_ptr<Node> x, std::shared_ptr<Node> y) {
    // Remove x from child list of y
    if (x->right == x) {
        y->child = nullptr;
    } else {
        y->child = x->right;
        x->left->right = x->right;
        x->right->left = x->left;
    }
    
    y->degree--;
    addToRootList(x);
    x->parent = nullptr;
    x->marked = false;
}

void FibonacciHeap::cascadingCut(std::shared_ptr<Node> y) {
    std::shared_ptr<Node> z = y->parent;
    if (z != nullptr) {
        if (!y->marked) {
            y->marked = true;
        } else {
            cut(y, z);
            cascadingCut(z);
        }
    }
}

void FibonacciHeap::addToRootList(std::shared_ptr<Node> node) {
    if (minNode == nullptr) {
        minNode = node;
        node->left = node;
        node->right = node;
    } else {
        node->right = minNode;
        node->left = minNode->left;
        minNode->left->right = node;
        minNode->left = node;
    }
}

void FibonacciHeap::removeFromRootList(std::shared_ptr<Node> node) {
    if (node->right == node) {
        minNode = nullptr;
    } else {
        node->left->right = node->right;
        node->right->left = node->left;
        if (minNode == node) {
            minNode = node->right;
        }
    }
}

std::vector<Order> FibonacciHeap::getAllOrders() const {
    std::vector<Order> result;
    for (const auto& pair : orderMap) {
        result.push_back(pair.second->order);
    }
    return result;
}

void FibonacciHeap::printHeap() const {
    if (minNode == nullptr) {
        std::cout << "Empty heap" << std::endl;
        return;
    }
    
    std::cout << "Fibonacci Heap (size: " << size << "):" << std::endl;
    std::shared_ptr<Node> current = minNode;
    do {
        std::cout << "Order ID: " << current->order.orderId 
                  << ", Price: " << current->order.price
                  << ", Quantity: " << current->order.quantity << std::endl;
        current = current->right;
    } while (current != minNode);
}
