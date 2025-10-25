#include "order_book.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <chrono>

class OrderBookSimulator {
private:
    OrderBook orderBook;
    std::mt19937 rng;
    std::uniform_real_distribution<double> priceDist;
    std::uniform_int_distribution<int> quantityDist;
    std::uniform_int_distribution<int> orderTypeDist;
    
public:
    OrderBookSimulator(const std::string& symbol) 
        : orderBook(symbol), rng(std::chrono::steady_clock::now().time_since_epoch().count()),
          priceDist(95.0, 105.0), quantityDist(1, 1000), orderTypeDist(0, 1) {}
    
    void runInteractiveDemo() {
        std::cout << "=== Real-Time Stock Market Order Book System ===" << std::endl;
        std::cout << "Commands:" << std::endl;
        std::cout << "  add <BUY/SELL> <MARKET/LIMIT> <price> <quantity> - Add order" << std::endl;
        std::cout << "  cancel <orderId> - Cancel order" << std::endl;
        std::cout << "  modify <orderId> <newPrice> <newQuantity> - Modify order" << std::endl;
        std::cout << "  book - Show order book" << std::endl;
        std::cout << "  trades - Show recent trades" << std::endl;
        std::cout << "  stats - Show statistics" << std::endl;
        std::cout << "  simulate <numOrders> - Run simulation" << std::endl;
        std::cout << "  quit - Exit" << std::endl;
        
        std::string command;
        while (std::cout << "\n> " && std::getline(std::cin, command)) {
            if (command == "quit") break;
            processCommand(command);
        }
    }
    
    void processCommand(const std::string& command) {
        std::istringstream iss(command);
        std::string cmd;
        iss >> cmd;
        
        if (cmd == "add") {
            std::string typeStr, kindStr;
            double price;
            int quantity;
            iss >> typeStr >> kindStr >> price >> quantity;
            
            OrderType type = (typeStr == "BUY") ? OrderType::BUY : OrderType::SELL;
            OrderKind kind = (kindStr == "MARKET") ? OrderKind::MARKET : OrderKind::LIMIT;
            
            std::string orderId = "ORD" + std::to_string(std::chrono::high_resolution_clock::now().time_since_epoch().count());
            Order order(orderId, type, kind, price, quantity);
            
            if (orderBook.addOrder(order)) {
                std::cout << "Order added: " << orderId << std::endl;
            } else {
                std::cout << "Failed to add order" << std::endl;
            }
        }
        else if (cmd == "cancel") {
            std::string orderId;
            iss >> orderId;
            
            if (orderBook.cancelOrder(orderId)) {
                std::cout << "Order cancelled: " << orderId << std::endl;
            } else {
                std::cout << "Order not found: " << orderId << std::endl;
            }
        }
        else if (cmd == "modify") {
            std::string orderId;
            double newPrice;
            int newQuantity;
            iss >> orderId >> newPrice >> newQuantity;
            
            if (orderBook.modifyOrder(orderId, newPrice, newQuantity)) {
                std::cout << "Order modified: " << orderId << std::endl;
            } else {
                std::cout << "Order not found: " << orderId << std::endl;
            }
        }
        else if (cmd == "book") {
            orderBook.printOrderBook();
        }
        else if (cmd == "trades") {
            orderBook.printTrades();
        }
        else if (cmd == "stats") {
            orderBook.printStatistics();
        }
        else if (cmd == "simulate") {
            int numOrders;
            iss >> numOrders;
            runSimulation(numOrders);
        }
        else {
            std::cout << "Unknown command: " << cmd << std::endl;
        }
    }
    
    void runSimulation(int numOrders) {
        std::cout << "Running simulation with " << numOrders << " orders..." << std::endl;
        
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < numOrders; i++) {
            OrderType type = (orderTypeDist(rng) == 0) ? OrderType::BUY : OrderType::SELL;
            OrderKind kind = (i % 10 == 0) ? OrderKind::MARKET : OrderKind::LIMIT; // 10% market orders
            double price = priceDist(rng);
            int quantity = quantityDist(rng);
            
            std::string orderId = "SIM" + std::to_string(i);
            Order order(orderId, type, kind, price, quantity);
            
            orderBook.addOrder(order);
            
            if (i % 1000 == 0 && i > 0) {
                std::cout << "Processed " << i << " orders..." << std::endl;
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "\nSimulation completed!" << std::endl;
        std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
        std::cout << "Orders per second: " << (numOrders * 1000.0 / duration.count()) << std::endl;
        
        orderBook.printStatistics();
    }
    
    void generateTestData(const std::string& filename, int numOrders) {
        std::ofstream file(filename);
        file << "orderId,type,kind,price,quantity\n";
        
        for (int i = 0; i < numOrders; i++) {
            OrderType type = (orderTypeDist(rng) == 0) ? OrderType::BUY : OrderType::SELL;
            OrderKind kind = (i % 10 == 0) ? OrderKind::MARKET : OrderKind::LIMIT;
            double price = priceDist(rng);
            int quantity = quantityDist(rng);
            
            std::string orderId = "TEST" + std::to_string(i);
            
            file << orderId << "," 
                 << (type == OrderType::BUY ? "BUY" : "SELL") << ","
                 << (kind == OrderKind::MARKET ? "MARKET" : "LIMIT") << ","
                 << price << "," << quantity << "\n";
        }
        
        file.close();
        std::cout << "Generated " << numOrders << " test orders in " << filename << std::endl;
    }
};

int main() {
    OrderBookSimulator simulator("AAPL");
    
    // Generate some test data
    simulator.generateTestData("data/sample_orders.csv", 1000);
    
    // Run interactive demo
    simulator.runInteractiveDemo();
    
    return 0;
}
