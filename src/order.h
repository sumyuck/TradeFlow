#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <chrono>

enum class OrderType {
    BUY,
    SELL
};

enum class OrderKind {
    MARKET,
    LIMIT
};

struct Order {
    std::string orderId;
    std::chrono::high_resolution_clock::time_point timestamp;
    OrderType type;        // BUY or SELL
    OrderKind kind;        // MARKET or LIMIT
    double price;          // For limit orders, ignored for market orders
    int quantity;
    int remainingQuantity; // For partial fills
    
    Order(const std::string& id, OrderType t, OrderKind k, double p, int q)
        : orderId(id), timestamp(std::chrono::high_resolution_clock::now()),
          type(t), kind(k), price(p), quantity(q), remainingQuantity(q) {}
    
    // For market orders
    Order(const std::string& id, OrderType t, int q)
        : orderId(id), timestamp(std::chrono::high_resolution_clock::now()),
          type(t), kind(OrderKind::MARKET), price(0.0), quantity(q), remainingQuantity(q) {}
    
    bool isMarketOrder() const { return kind == OrderKind::MARKET; }
    bool isLimitOrder() const { return kind == OrderKind::LIMIT; }
    bool isBuyOrder() const { return type == OrderType::BUY; }
    bool isSellOrder() const { return type == OrderType::SELL; }
    
    // For Fibonacci heap comparison (min-heap for buy orders, max-heap for sell orders)
    bool operator<(const Order& other) const {
        if (isBuyOrder()) {
            // For buy orders: higher price has higher priority (min-heap with negated prices)
            return price > other.price;
        } else {
            // For sell orders: lower price has higher priority (min-heap)
            return price < other.price;
        }
    }
    
    bool operator>(const Order& other) const {
        return other < *this;
    }
    
    bool operator==(const Order& other) const {
        return orderId == other.orderId;
    }
};

#endif // ORDER_H
