#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include "fibonacci_heap.h"
#include "red_black_tree.h"
#include "order.h"
#include <vector>
#include <string>

struct Trade {
    std::string buyOrderId;
    std::string sellOrderId;
    double price;
    int quantity;
    std::chrono::high_resolution_clock::time_point timestamp;
    
    Trade(const std::string& buyId, const std::string& sellId, double p, int q)
        : buyOrderId(buyId), sellOrderId(sellId), price(p), quantity(q),
          timestamp(std::chrono::high_resolution_clock::now()) {}
};

class OrderBook {
private:
    FibonacciHeap buyOrders;    // Min-heap for buy orders (highest price priority)
    FibonacciHeap sellOrders;   // Min-heap for sell orders (lowest price priority)
    RedBlackTree orderHistory;   // All orders for lookup and cancellation
    
    std::vector<Trade> trades;
    std::string symbol;
    
    // Helper functions
    void executeTrade(const Order& buyOrder, const Order& sellOrder, int quantity);
    bool canMatch(const Order& buyOrder, const Order& sellOrder) const;
    int calculateTradeQuantity(const Order& buyOrder, const Order& sellOrder) const;
    
public:
    OrderBook(const std::string& stockSymbol);
    
    // Core operations
    bool addOrder(const Order& order);
    bool cancelOrder(const std::string& orderId);
    bool modifyOrder(const std::string& orderId, double newPrice, int newQuantity);
    
    // Query functions
    std::vector<Order> getBuyOrders() const;
    std::vector<Order> getSellOrders() const;
    std::vector<Trade> getTrades() const { return trades; }
    
    // Market data
    double getBestBid() const;
    double getBestAsk() const;
    double getSpread() const;
    int getTotalVolume() const;
    
    // Order book depth
    std::vector<std::pair<double, int>> getBuyDepth(int levels = 5) const;
    std::vector<std::pair<double, int>> getSellDepth(int levels = 5) const;
    
    // Statistics
    int getOrderCount() const;
    int getTradeCount() const;
    double getTotalTradeValue() const;
    
    // For debugging and analysis
    void printOrderBook() const;
    void printTrades() const;
    void printStatistics() const;
    
    // Export functions for visualization
    std::vector<std::pair<double, int>> exportBuyDepth() const;
    std::vector<std::pair<double, int>> exportSellDepth() const;
    std::vector<Trade> exportTrades() const { return trades; }
};

#endif // ORDER_BOOK_H
