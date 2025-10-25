<!-- de7613b5-b2ba-4ce7-a44c-7b81f6239218 6509453c-7a65-4dc6-8f4f-afc573eb57b5 -->
# Real-Time Stock Market Order Book System

## Project Overview

Design and implement a high-performance order matching system that handles limit orders, market orders, and order cancellations using advanced data structures (Fibonacci Heap + Red-Black Tree).

## Core Components

### 1. Data Structures Implementation (C++)

**Fibonacci Heap** (`fibonacci_heap.h/cpp`)

- Min-heap for buy orders (highest price priority)
- Max-heap for sell orders (lowest price priority)
- Support for: insert O(1), extract-min O(log n), decrease-key O(1) amortized
- Key operations: insert order, get best price, cancel order (decrease-key + delete)

**Red-Black Tree** (`red_black_tree.h/cpp`)

- Store order history and all active orders by order ID
- Maintain orders at each price level with timestamp ordering
- Operations: insert O(log n), search O(log n), delete O(log n)
- Enable fast order lookup for cancellation and modification

**Order Book Engine** (`order_book.h/cpp`)

- Core matching logic with price-time priority
- Order types: Market orders, Limit orders
- Matching algorithm:
  - Market buy: match with lowest sell price
  - Market sell: match with highest buy price
  - Limit orders: add to book if no match, partial fills supported
- Trade execution and order book state management

### 2. Order Types and Matching Logic

**Order Structure:**

- Order ID, Timestamp, Type (BUY/SELL), Price, Quantity, Order Type (MARKET/LIMIT)

**Matching Rules:**

- Price-Time Priority: Best price first, then earliest timestamp
- Partial fills allowed
- Market orders execute immediately at best available price

### 3. Test Cases and Simulation

**Test Scenarios** (`test_order_book.cpp`)

- Basic order insertion and matching
- Price-time priority validation
- High-frequency trading simulation (10,000+ orders)
- Stress test with concurrent buy/sell orders
- Edge cases: empty book, large orders, order cancellation

### 4. Performance Analysis

**Complexity Analysis Document** (`ANALYSIS.md`)

- Theoretical time complexity for each operation
- Space complexity analysis
- Comparison with naive approaches (array, simple heap)
- Experimental performance metrics with graphs
- Trade-offs: Fibonacci Heap vs Binary Heap, RB Tree vs AVL Tree

### 5. Visualization and Demo (Python)

**Visualization Script** (`visualize_orderbook.py`)

- Real-time order book depth chart
- Order flow animation
- Trade execution timeline
- Performance metrics dashboard (orders/second, latency)
- Uses matplotlib/plotly for interactive graphs

**Data Generator** (`generate_orders.py`)

- Generate realistic order sequences
- Export to CSV for C++ program input
- Configurable: stock symbol, price ranges, order frequency

### 6. Documentation and Presentation

**README.md**

- Project description and real-world context
- Setup and build instructions
- Usage examples with sample output

**REPORT.md** (Comprehensive Technical Report)

- Problem statement and motivation
- Algorithm design decisions
- Data structure choice justification
- Implementation details with code snippets
- Performance evaluation results
- Challenges and solutions
- Future enhancements

**Presentation Slides** (`presentation.pptx` or `slides.md`)

- Problem overview with stock market context
- Why Fibonacci Heap + RB Tree?
- Architecture diagram
- Live demo walkthrough
- Performance results with graphs
- Conclusion and key learnings

## File Structure

```
DAA/
├── src/
│   ├── fibonacci_heap.h
│   ├── fibonacci_heap.cpp
│   ├── red_black_tree.h
│   ├── red_black_tree.cpp
│   ├── order_book.h
│   ├── order_book.cpp
│   ├── order.h
│   └── main.cpp
├── tests/
│   ├── test_order_book.cpp
│   └── test_data_structures.cpp
├── visualization/
│   ├── visualize_orderbook.py
│   ├── generate_orders.py
│   └── requirements.txt
├── data/
│   ├── sample_orders.csv
│   └── output_trades.csv
├── docs/
│   ├── ANALYSIS.md
│   ├── REPORT.md
│   └── presentation.pdf
├── CMakeLists.txt
├── Makefile
└── README.md
```

## Key Algorithmic Innovations

1. **Hybrid Data Structure Approach**: Fibonacci Heap for O(1) best-price access + RB Tree for O(log n) order lookup
2. **Price-Time Priority**: Ensures fairness in matching (financial regulation requirement)
3. **Efficient Cancellation**: Decrease-key operation in Fib Heap makes cancellation faster than rebuild
4. **Scalability**: Handle 10,000+ orders with sub-millisecond latency per operation

## Success Criteria

- Correct order matching with price-time priority
- Performance benchmarks showing algorithmic efficiency
- Complete analysis comparing different data structure choices
- Professional presentation with visualizations
- Clean, well-documented code following best practices

### To-dos

- [ ] Implement Fibonacci Heap and Red-Black Tree in C++ with all core operations
- [ ] Build Order Book matching engine using the implemented data structures
- [ ] Create comprehensive test suite with edge cases and performance benchmarks
- [ ] Develop Python visualization tools for order book depth and trade execution
- [ ] Write detailed algorithmic analysis with complexity proofs and comparisons
- [ ] Create technical report and presentation slides with performance graphs