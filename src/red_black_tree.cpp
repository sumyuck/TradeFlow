#include "red_black_tree.h"
#include <iostream>
#include <algorithm>
#include <map>

RedBlackTree::RedBlackTree() {
    nil = std::make_shared<Node>(Order("", OrderType::BUY, OrderKind::LIMIT, 0.0, 0));
    nil->color = Color::BLACK;
    root = nil;
}

RedBlackTree::~RedBlackTree() {
    // Smart pointers will handle cleanup automatically
}

void RedBlackTree::insert(const Order& order) {
    std::shared_ptr<Node> z = std::make_shared<Node>(order);
    std::shared_ptr<Node> y = nil;
    std::shared_ptr<Node> x = root;
    
    while (x != nil) {
        y = x;
        if (z->order.orderId < x->order.orderId) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    
    z->parent = y;
    if (y == nil) {
        root = z;
    } else if (z->order.orderId < y->order.orderId) {
        y->left = z;
    } else {
        y->right = z;
    }
    
    z->left = nil;
    z->right = nil;
    z->color = Color::RED;
    insertFixup(z);
}

bool RedBlackTree::remove(const std::string& orderId) {
    std::shared_ptr<Node> z = search(orderId);
    if (z == nil) {
        return false;
    }
    
    std::shared_ptr<Node> y = z;
    std::shared_ptr<Node> x;
    Color yOriginalColor = y->color;
    
    if (z->left == nil) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == nil) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z) {
            x->parent = y;
        } else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    
    if (yOriginalColor == Color::BLACK) {
        deleteFixup(x);
    }
    
    return true;
}

std::shared_ptr<RedBlackTree::Node> RedBlackTree::search(const std::string& orderId) const {
    std::shared_ptr<Node> x = root;
    while (x != nil) {
        if (orderId == x->order.orderId) {
            return x;
        } else if (orderId < x->order.orderId) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return nil;
}

std::vector<Order> RedBlackTree::getAllOrders() const {
    std::vector<Order> result;
    inorderTraversal(root, result);
    return result;
}

std::vector<Order> RedBlackTree::getOrdersByPrice(double price) const {
    std::vector<Order> result;
    std::vector<Order> allOrders = getAllOrders();
    
    for (const auto& order : allOrders) {
        if (order.price == price) {
            result.push_back(order);
        }
    }
    
    return result;
}

std::vector<Order> RedBlackTree::getOrdersByType(OrderType type) const {
    std::vector<Order> result;
    std::vector<Order> allOrders = getAllOrders();
    
    for (const auto& order : allOrders) {
        if (order.type == type) {
            result.push_back(order);
        }
    }
    
    return result;
}

void RedBlackTree::printTree() const {
    if (root == nil) {
        std::cout << "Empty tree" << std::endl;
        return;
    }
    printTreeHelper(root, 0);
}

int RedBlackTree::getHeight() const {
    return getHeightHelper(root);
}

void RedBlackTree::leftRotate(std::shared_ptr<Node> x) {
    std::shared_ptr<Node> y = x->right;
    x->right = y->left;
    
    if (y->left != nil) {
        y->left->parent = x;
    }
    
    y->parent = x->parent;
    if (x->parent == nil) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    
    y->left = x;
    x->parent = y;
}

void RedBlackTree::rightRotate(std::shared_ptr<Node> y) {
    std::shared_ptr<Node> x = y->left;
    y->left = x->right;
    
    if (x->right != nil) {
        x->right->parent = y;
    }
    
    x->parent = y->parent;
    if (y->parent == nil) {
        root = x;
    } else if (y == y->parent->right) {
        y->parent->right = x;
    } else {
        y->parent->left = x;
    }
    
    x->right = y;
    y->parent = x;
}

void RedBlackTree::insertFixup(std::shared_ptr<Node> z) {
    while (z->parent->color == Color::RED) {
        if (z->parent == z->parent->parent->left) {
            std::shared_ptr<Node> y = z->parent->parent->right;
            if (y->color == Color::RED) {
                z->parent->color = Color::BLACK;
                y->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                rightRotate(z->parent->parent);
            }
        } else {
            std::shared_ptr<Node> y = z->parent->parent->left;
            if (y->color == Color::RED) {
                z->parent->color = Color::BLACK;
                y->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = Color::BLACK;
}

void RedBlackTree::deleteFixup(std::shared_ptr<Node> x) {
    while (x != root && x->color == Color::BLACK) {
        if (x == x->parent->left) {
            std::shared_ptr<Node> w = x->parent->right;
            if (w->color == Color::RED) {
                w->color = Color::BLACK;
                x->parent->color = Color::RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == Color::BLACK && w->right->color == Color::BLACK) {
                w->color = Color::RED;
                x = x->parent;
            } else {
                if (w->right->color == Color::BLACK) {
                    w->left->color = Color::BLACK;
                    w->color = Color::RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = Color::BLACK;
                w->right->color = Color::BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {
            std::shared_ptr<Node> w = x->parent->left;
            if (w->color == Color::RED) {
                w->color = Color::BLACK;
                x->parent->color = Color::RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == Color::BLACK && w->left->color == Color::BLACK) {
                w->color = Color::RED;
                x = x->parent;
            } else {
                if (w->left->color == Color::BLACK) {
                    w->right->color = Color::BLACK;
                    w->color = Color::RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = Color::BLACK;
                w->left->color = Color::BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = Color::BLACK;
}

void RedBlackTree::transplant(std::shared_ptr<Node> u, std::shared_ptr<Node> v) {
    if (u->parent == nil) {
        root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    v->parent = u->parent;
}

std::shared_ptr<RedBlackTree::Node> RedBlackTree::minimum(std::shared_ptr<Node> node) const {
    while (node->left != nil) {
        node = node->left;
    }
    return node;
}

std::shared_ptr<RedBlackTree::Node> RedBlackTree::maximum(std::shared_ptr<Node> node) const {
    while (node->right != nil) {
        node = node->right;
    }
    return node;
}

void RedBlackTree::inorderTraversal(std::shared_ptr<Node> node, std::vector<Order>& result) const {
    if (node != nil) {
        inorderTraversal(node->left, result);
        result.push_back(node->order);
        inorderTraversal(node->right, result);
    }
}

void RedBlackTree::printTreeHelper(std::shared_ptr<Node> node, int space) const {
    if (node == nil) return;
    
    space += 10;
    printTreeHelper(node->right, space);
    
    std::cout << std::endl;
    for (int i = 10; i < space; i++) {
        std::cout << " ";
    }
    std::cout << node->order.orderId << " (" << (node->color == Color::RED ? "R" : "B") << ")" << std::endl;
    
    printTreeHelper(node->left, space);
}

int RedBlackTree::getHeightHelper(std::shared_ptr<Node> node) const {
    if (node == nil) return 0;
    return 1 + std::max(getHeightHelper(node->left), getHeightHelper(node->right));
}
