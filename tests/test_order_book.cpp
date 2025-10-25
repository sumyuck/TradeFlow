#include "order_book.h"
#include <cassert>
#include <iostream>
#include <chrono>
#include <random>
#include <thread>

class OrderBookTester {
private:
    OrderBook orderBook;
    std::mt19937 rng;
    
public:
    OrderBookTester() : orderBook("TEST"), rng(std::chrono::steady_clock::now().time_since_epoch().count()) {}
    
    void runAllTests() {
        std::cout << "=== Running Order Book Tests ===" << std::endl;
        
        testBasicOrderInsertion();
        testOrderMatching();
        testPriceTimePriority();
        testOrderCancellation();
        testOrderModification();
        testMarketOrders();
        testPartialFills();
        testEdgeCases();
        testPerformance();
        
        std::cout << "\n=== All Tests Passed! ===" << std::endl;
    }
    
    void testBasicOrderInsertion() {
        std::cout << "Testing basic order insertion..." << std::endl;
        
        Order buyOrder("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 100);
        Order sellOrder("SELL1", OrderType::SELL, OrderKind::LIMIT, 101.0, 50);
        
        assert(orderBook.addOrder(buyOrder));
        assert(orderBook.addOrder(sellOrder));
        
        assert(orderBook.getOrderCount() == 2);
        assert(orderBook.getBestBid() == 100.0);
        assert(orderBook.getBestAsk() == 101.0);
        assert(orderBook.getSpread() == 1.0);
        
        std::cout << "✓ Basic order insertion test passed" << std::endl;
    }
    
    void testOrderMatching() {
        std::cout << "Testing order matching..." << std::endl;
        
        // Clear previous orders
        orderBook = OrderBook("TEST");
        
        // Add matching orders
        Order buyOrder("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 100);
        Order sellOrder("SELL1", OrderType::SELL, OrderKind::LIMIT, 99.0, 50);
        
        orderBook.addOrder(buyOrder);
        orderBook.addOrder(sellOrder);
        
        // Should have 1 trade
        assert(orderBook.getTradeCount() == 1);
        assert(orderBook.getOrderCount() == 1); // Only buy order remains
        
        auto trades = orderBook.getTrades();
        assert(trades[0].price == 99.0); // Price of limit order
        assert(trades[0].quantity == 50);
        
        std::cout << "✓ Order matching test passed" << std::endl;
    }
    
    void testPriceTimePriority() {
        std::cout << "Testing price-time priority..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        // Add orders with same price but different times
        Order buy1("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 100);
        Order buy2("BUY2", OrderType::BUY, OrderKind::LIMIT, 100.0, 50);
        Order buy3("BUY3", OrderType::BUY, OrderKind::LIMIT, 99.0, 75);
        
        orderBook.addOrder(buy1);
        orderBook.addOrder(buy2);
        orderBook.addOrder(buy3);
        
        // Best bid should be 100.0 (highest price)
        assert(orderBook.getBestBid() == 100.0);
        
        // Add sell order that matches with best price
        Order sellOrder("SELL1", OrderType::SELL, OrderKind::LIMIT, 100.0, 30);
        orderBook.addOrder(sellOrder);
        
        // Should match with first buy order (price-time priority)
        auto trades = orderBook.getTrades();
        assert(trades[0].buyOrderId == "BUY1");
        
        std::cout << "✓ Price-time priority test passed" << std::endl;
    }
    
    void testOrderCancellation() {
        std::cout << "Testing order cancellation..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        Order buyOrder("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 100);
        orderBook.addOrder(buyOrder);
        
        assert(orderBook.getOrderCount() == 1);
        
        // Cancel order
        assert(orderBook.cancelOrder("BUY1"));
        assert(orderBook.getOrderCount() == 0);
        
        // Try to cancel non-existent order
        assert(!orderBook.cancelOrder("NONEXISTENT"));
        
        std::cout << "✓ Order cancellation test passed" << std::endl;
    }
    
    void testOrderModification() {
        std::cout << "Testing order modification..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        Order buyOrder("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 100);
        orderBook.addOrder(buyOrder);
        
        // Modify order
        assert(orderBook.modifyOrder("BUY1", 105.0, 150));
        
        auto buyOrders = orderBook.getBuyOrders();
        assert(buyOrders[0].price == 105.0);
        assert(buyOrders[0].quantity == 150);
        
        std::cout << "✓ Order modification test passed" << std::endl;
    }
    
    void testMarketOrders() {
        std::cout << "Testing market orders..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        // Add limit orders first
        Order sellOrder("SELL1", OrderType::SELL, OrderKind::LIMIT, 100.0, 50);
        orderBook.addOrder(sellOrder);
        
        // Add market buy order
        Order marketBuy("MARKET1", OrderType::BUY, 30);
        orderBook.addOrder(marketBuy);
        
        // Should execute immediately
        assert(orderBook.getTradeCount() == 1);
        assert(orderBook.getOrderCount() == 1); // Only sell order remains
        
        auto trades = orderBook.getTrades();
        assert(trades[0].price == 100.0);
        assert(trades[0].quantity == 30);
        
        std::cout << "✓ Market orders test passed" << std::endl;
    }
    
    void testPartialFills() {
        std::cout << "Testing partial fills..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        // Add large buy order
        Order buyOrder("BUY1", OrderType::BUY, OrderKind::LIMIT, 100.0, 1000);
        orderBook.addOrder(buyOrder);
        
        // Add smaller sell orders
        Order sell1("SELL1", OrderType::SELL, OrderKind::LIMIT, 99.0, 300);
        Order sell2("SELL2", OrderType::SELL, OrderKind::LIMIT, 98.0, 200);
        
        orderBook.addOrder(sell1);
        orderBook.addOrder(sell2);
        
        // Should have 2 trades
        assert(orderBook.getTradeCount() == 2);
        
        // Buy order should still have remaining quantity
        auto buyOrders = orderBook.getBuyOrders();
        assert(buyOrders[0].remainingQuantity == 500);
        
        std::cout << "✓ Partial fills test passed" << std::endl;
    }
    
    void testEdgeCases() {
        std::cout << "Testing edge cases..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        // Test empty order book
        assert(orderBook.getBestBid() == 0.0);
        assert(orderBook.getBestAsk() == 0.0);
        assert(orderBook.getSpread() == 0.0);
        
        // Test order with zero quantity
        Order zeroOrder("ZERO1", OrderType::BUY, OrderKind::LIMIT, 100.0, 0);
        orderBook.addOrder(zeroOrder);
        assert(orderBook.getOrderCount() == 0); // Should not add zero quantity orders
        
        // Test market order with no matching orders
        Order marketBuy("MARKET1", OrderType::BUY, 100);
        orderBook.addOrder(marketBuy);
        assert(orderBook.getTradeCount() == 0);
        assert(orderBook.getOrderCount() == 0); // Market order should be removed if no match
        
        std::cout << "✓ Edge cases test passed" << std::endl;
    }
    
    void testPerformance() {
        std::cout << "Testing performance..." << std::endl;
        
        orderBook = OrderBook("TEST");
        
        const int numOrders = 10000;
        auto start = std::chrono::high_resolution_clock::now();
        
        // Generate random orders
        std::uniform_real_distribution<double> priceDist(95.0, 105.0);
        std::uniform_int_distribution<int> quantityDist(1, 100);
        std::uniform_int_distribution<int> typeDist(0, 1);
        
        for (int i = 0; i < numOrders; i++) {
            OrderType type = (typeDist(rng) == 0) ? OrderType::BUY : OrderType::SELL;
            OrderKind kind = (i % 10 == 0) ? OrderKind::MARKET : OrderKind::LIMIT;
            double price = priceDist(rng);
            int quantity = quantityDist(rng);
            
            std::string orderId = "PERF" + std::to_string(i);
            Order order(orderId, type, kind, price, quantity);
            
            orderBook.addOrder(order);
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        double ordersPerSecond = (numOrders * 1000.0) / duration.count();
        
        std::cout << "Processed " << numOrders << " orders in " << duration.count() << " ms" << std::endl;
        std::cout << "Performance: " << ordersPerSecond << " orders/second" << std::endl;
        
        // Performance should be reasonable (at least 1000 orders/second)
        assert(ordersPerSecond > 1000);
        
        std::cout << "✓ Performance test passed" << std::endl;
    }
};

int main() {
    OrderBookTester tester;
    tester.runAllTests();
    return 0;
}
