#include "order_book.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <map>
#include <thread>
#include <chrono>

OrderBook::OrderBook(const std::string& stockSymbol) : symbol(stockSymbol) {}

bool OrderBook::addOrder(const Order& order) {
    // Add to order history first
    orderHistory.insert(order);
    
    if (order.isMarketOrder()) {
        // Market orders execute immediately
        if (order.isBuyOrder()) {
            // Market buy: match with best sell orders
            while (!sellOrders.isEmpty() && order.remainingQuantity > 0) {
                Order bestSell = sellOrders.peekMin();
                if (canMatch(order, bestSell)) {
                    int tradeQuantity = calculateTradeQuantity(order, bestSell);
                    Order sellOrder = sellOrders.extractMin();
                    
                    // Update remaining quantities
                    Order updatedBuyOrder = order;
                    updatedBuyOrder.remainingQuantity -= tradeQuantity;
                    Order updatedSellOrder = sellOrder;
                    updatedSellOrder.remainingQuantity -= tradeQuantity;
                    
                    executeTrade(updatedBuyOrder, updatedSellOrder, tradeQuantity);
                    
                    // If sell order still has quantity, put it back
                    if (updatedSellOrder.remainingQuantity > 0) {
                        sellOrders.insert(updatedSellOrder);
                    }
                } else {
                    break;
                }
            }
        } else {
            // Market sell: match with best buy orders
            while (!buyOrders.isEmpty() && order.remainingQuantity > 0) {
                Order bestBuy = buyOrders.peekMin();
                if (canMatch(bestBuy, order)) {
                    int tradeQuantity = calculateTradeQuantity(bestBuy, order);
                    Order buyOrder = buyOrders.extractMin();
                    
                    // Update remaining quantities
                    Order updatedBuyOrder = buyOrder;
                    updatedBuyOrder.remainingQuantity -= tradeQuantity;
                    Order updatedSellOrder = order;
                    updatedSellOrder.remainingQuantity -= tradeQuantity;
                    
                    executeTrade(updatedBuyOrder, updatedSellOrder, tradeQuantity);
                    
                    // If buy order still has quantity, put it back
                    if (updatedBuyOrder.remainingQuantity > 0) {
                        buyOrders.insert(updatedBuyOrder);
                    }
                } else {
                    break;
                }
            }
        }
    } else {
        // Limit orders: try to match first, then add to book
        bool fullyMatched = false;
        
        if (order.isBuyOrder()) {
            // Try to match with existing sell orders
            std::vector<Order> tempSellOrders;
            while (!sellOrders.isEmpty() && order.remainingQuantity > 0) {
                Order bestSell = sellOrders.peekMin();
                if (canMatch(order, bestSell)) {
                    int tradeQuantity = calculateTradeQuantity(order, bestSell);
                    Order sellOrder = sellOrders.extractMin();
                    
                    Order updatedBuyOrder = order;
                    updatedBuyOrder.remainingQuantity -= tradeQuantity;
                    Order updatedSellOrder = sellOrder;
                    updatedSellOrder.remainingQuantity -= tradeQuantity;
                    
                    executeTrade(updatedBuyOrder, updatedSellOrder, tradeQuantity);
                    
                    if (updatedSellOrder.remainingQuantity > 0) {
                        tempSellOrders.push_back(updatedSellOrder);
                    }
                } else {
                    break;
                }
            }
            
            // Put back unmatched sell orders
            for (const auto& sellOrder : tempSellOrders) {
                sellOrders.insert(sellOrder);
            }
            
            // If buy order still has quantity, add to book
            if (order.remainingQuantity > 0) {
                buyOrders.insert(order);
            } else {
                fullyMatched = true;
            }
        } else {
            // Try to match with existing buy orders
            std::vector<Order> tempBuyOrders;
            while (!buyOrders.isEmpty() && order.remainingQuantity > 0) {
                Order bestBuy = buyOrders.peekMin();
                if (canMatch(bestBuy, order)) {
                    int tradeQuantity = calculateTradeQuantity(bestBuy, order);
                    Order buyOrder = buyOrders.extractMin();
                    
                    Order updatedBuyOrder = buyOrder;
                    updatedBuyOrder.remainingQuantity -= tradeQuantity;
                    Order updatedSellOrder = order;
                    updatedSellOrder.remainingQuantity -= tradeQuantity;
                    
                    executeTrade(updatedBuyOrder, updatedSellOrder, tradeQuantity);
                    
                    if (updatedBuyOrder.remainingQuantity > 0) {
                        tempBuyOrders.push_back(updatedBuyOrder);
                    }
                } else {
                    break;
                }
            }
            
            // Put back unmatched buy orders
            for (const auto& buyOrder : tempBuyOrders) {
                buyOrders.insert(buyOrder);
            }
            
            // If sell order still has quantity, add to book
            if (order.remainingQuantity > 0) {
                sellOrders.insert(order);
            } else {
                fullyMatched = true;
            }
        }
        
        if (fullyMatched) {
            // Remove from order history if fully matched
            orderHistory.remove(order.orderId);
        }
    }
    
    return true;
}

bool OrderBook::cancelOrder(const std::string& orderId) {
    // Check if order exists
    auto orderNode = orderHistory.search(orderId);
    if (orderNode == nullptr) {
        return false;
    }
    
    Order order = orderNode->order;
    
    // Remove from appropriate heap
    if (order.isBuyOrder()) {
        buyOrders.deleteOrder(orderId);
    } else {
        sellOrders.deleteOrder(orderId);
    }
    
    // Remove from order history
    orderHistory.remove(orderId);
    
    return true;
}

bool OrderBook::modifyOrder(const std::string& orderId, double newPrice, int newQuantity) {
    // Cancel existing order
    if (!cancelOrder(orderId)) {
        return false;
    }
    
    // Create new order with same ID but updated parameters
    Order newOrder(orderId, orderHistory.search(orderId)->order.type, 
                  OrderKind::LIMIT, newPrice, newQuantity);
    
    // Add the modified order
    return addOrder(newOrder);
}

std::vector<Order> OrderBook::getBuyOrders() const {
    return buyOrders.getAllOrders();
}

std::vector<Order> OrderBook::getSellOrders() const {
    return sellOrders.getAllOrders();
}

double OrderBook::getBestBid() const {
    if (buyOrders.isEmpty()) {
        return 0.0;
    }
    return buyOrders.peekMin().price;
}

double OrderBook::getBestAsk() const {
    if (sellOrders.isEmpty()) {
        return 0.0;
    }
    return sellOrders.peekMin().price;
}

double OrderBook::getSpread() const {
    double bid = getBestBid();
    double ask = getBestAsk();
    return (ask > 0 && bid > 0) ? ask - bid : 0.0;
}

int OrderBook::getTotalVolume() const {
    int volume = 0;
    for (const auto& trade : trades) {
        volume += trade.quantity;
    }
    return volume;
}

std::vector<std::pair<double, int>> OrderBook::getBuyDepth(int levels) const {
    std::vector<std::pair<double, int>> depth;
    std::vector<Order> buyOrdersList = buyOrders.getAllOrders();
    
    // Group by price and sum quantities
    std::map<double, int> priceMap;
    for (const auto& order : buyOrdersList) {
        priceMap[order.price] += order.remainingQuantity;
    }
    
    // Convert to vector and sort by price (descending)
    for (const auto& pair : priceMap) {
        depth.push_back(pair);
    }
    std::sort(depth.begin(), depth.end(), 
              [](const auto& a, const auto& b) { return a.first > b.first; });
    
    // Limit to requested levels
    if (depth.size() > levels) {
        depth.resize(levels);
    }
    
    return depth;
}

std::vector<std::pair<double, int>> OrderBook::getSellDepth(int levels) const {
    std::vector<std::pair<double, int>> depth;
    std::vector<Order> sellOrdersList = sellOrders.getAllOrders();
    
    // Group by price and sum quantities
    std::map<double, int> priceMap;
    for (const auto& order : sellOrdersList) {
        priceMap[order.price] += order.remainingQuantity;
    }
    
    // Convert to vector and sort by price (ascending)
    for (const auto& pair : priceMap) {
        depth.push_back(pair);
    }
    std::sort(depth.begin(), depth.end(), 
              [](const auto& a, const auto& b) { return a.first < b.first; });
    
    // Limit to requested levels
    if (depth.size() > levels) {
        depth.resize(levels);
    }
    
    return depth;
}

int OrderBook::getOrderCount() const {
    return buyOrders.getSize() + sellOrders.getSize();
}

int OrderBook::getTradeCount() const {
    return trades.size();
}

double OrderBook::getTotalTradeValue() const {
    double totalValue = 0.0;
    for (const auto& trade : trades) {
        totalValue += trade.price * trade.quantity;
    }
    return totalValue;
}

void OrderBook::executeTrade(const Order& buyOrder, const Order& sellOrder, int quantity) {
    double tradePrice = sellOrder.price; // Price of the limit order
    Trade trade(buyOrder.orderId, sellOrder.orderId, tradePrice, quantity);
    trades.push_back(trade);
}

bool OrderBook::canMatch(const Order& buyOrder, const Order& sellOrder) const {
    return buyOrder.price >= sellOrder.price;
}

int OrderBook::calculateTradeQuantity(const Order& buyOrder, const Order& sellOrder) const {
    return std::min(buyOrder.remainingQuantity, sellOrder.remainingQuantity);
}

void OrderBook::printOrderBook() const {
    std::cout << "\n=== Order Book for " << symbol << " ===" << std::endl;
    std::cout << "Best Bid: $" << std::fixed << std::setprecision(2) << getBestBid() << std::endl;
    std::cout << "Best Ask: $" << std::fixed << std::setprecision(2) << getBestAsk() << std::endl;
    std::cout << "Spread: $" << std::fixed << std::setprecision(2) << getSpread() << std::endl;
    
    std::cout << "\nBuy Orders:" << std::endl;
    auto buyDepth = getBuyDepth(5);
    for (const auto& level : buyDepth) {
        std::cout << "  $" << std::fixed << std::setprecision(2) << level.first 
                  << " - " << level.second << " shares" << std::endl;
    }
    
    std::cout << "\nSell Orders:" << std::endl;
    auto sellDepth = getSellDepth(5);
    for (const auto& level : sellDepth) {
        std::cout << "  $" << std::fixed << std::setprecision(2) << level.first 
                  << " - " << level.second << " shares" << std::endl;
    }
}

void OrderBook::printTrades() const {
    std::cout << "\n=== Recent Trades ===" << std::endl;
    for (const auto& trade : trades) {
        std::cout << "Trade: " << trade.buyOrderId << " <-> " << trade.sellOrderId
                  << " @ $" << std::fixed << std::setprecision(2) << trade.price
                  << " x " << trade.quantity << " shares" << std::endl;
    }
}

void OrderBook::printStatistics() const {
    std::cout << "\n=== Order Book Statistics ===" << std::endl;
    std::cout << "Total Orders: " << getOrderCount() << std::endl;
    std::cout << "Total Trades: " << getTradeCount() << std::endl;
    std::cout << "Total Volume: " << getTotalVolume() << " shares" << std::endl;
    std::cout << "Total Value: $" << std::fixed << std::setprecision(2) << getTotalTradeValue() << std::endl;
}

std::vector<std::pair<double, int>> OrderBook::exportBuyDepth() const {
    return getBuyDepth(10); // Export more levels for visualization
}

std::vector<std::pair<double, int>> OrderBook::exportSellDepth() const {
    return getSellDepth(10); // Export more levels for visualization
}
