#!/usr/bin/env python3
"""
Order Book Visualization Tool
Generates realistic order sequences and visualizes order book depth and trade execution
"""

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
from datetime import datetime, timedelta
import random
import json
import argparse

class OrderGenerator:
    def __init__(self, symbol="AAPL", base_price=100.0):
        self.symbol = symbol
        self.base_price = base_price
        self.order_id_counter = 0
        
    def generate_orders(self, num_orders=1000, time_span_hours=1):
        """Generate realistic order sequences"""
        orders = []
        start_time = datetime.now()
        
        # Market parameters
        volatility = 0.02  # 2% volatility
        trend = 0.001      # Slight upward trend
        
        current_price = self.base_price
        
        for i in range(num_orders):
            # Time progression (more orders during market hours)
            time_offset = timedelta(seconds=random.randint(1, 10))
            order_time = start_time + timedelta(hours=i * time_span_hours / num_orders) + time_offset
            
            # Price evolution with random walk
            price_change = np.random.normal(trend, volatility) * current_price
            current_price = max(current_price + price_change, 1.0)  # Prevent negative prices
            
            # Order parameters
            order_type = random.choice(['BUY', 'SELL'])
            order_kind = random.choices(['MARKET', 'LIMIT'], weights=[0.1, 0.9])[0]
            
            if order_kind == 'MARKET':
                price = 0.0  # Market orders don't have price
            else:
                # Limit orders around current price with some spread
                spread = random.uniform(0.01, 0.05) * current_price
                if order_type == 'BUY':
                    price = current_price - random.uniform(0, spread)
                else:
                    price = current_price + random.uniform(0, spread)
            
            # Quantity distribution (more small orders)
            quantity = int(np.random.lognormal(mean=3, sigma=1))
            quantity = max(1, min(quantity, 10000))  # Reasonable bounds
            
            order = {
                'orderId': f"{self.symbol}_{self.order_id_counter:06d}",
                'timestamp': order_time.isoformat(),
                'type': order_type,
                'kind': order_kind,
                'price': round(price, 2),
                'quantity': quantity,
                'remainingQuantity': quantity
            }
            
            orders.append(order)
            self.order_id_counter += 1
            
        return orders
    
    def save_orders_to_csv(self, orders, filename):
        """Save orders to CSV file"""
        df = pd.DataFrame(orders)
        df.to_csv(filename, index=False)
        print(f"Saved {len(orders)} orders to {filename}")
    
    def generate_market_scenarios(self):
        """Generate different market scenarios"""
        scenarios = {}
        
        # Normal market
        scenarios['normal'] = self.generate_orders(1000, 1)
        
        # High volatility
        original_volatility = 0.02
        self.base_price = 100.0
        scenarios['volatile'] = self.generate_orders(1000, 1)
        
        # Trending market
        scenarios['trending'] = self.generate_orders(1000, 1)
        
        # High frequency trading
        scenarios['hft'] = self.generate_orders(5000, 0.5)  # More orders in shorter time
        
        return scenarios

class OrderBookVisualizer:
    def __init__(self):
        plt.style.use('seaborn-v0_8')
        self.colors = {
            'buy': '#2E8B57',    # Sea Green
            'sell': '#DC143C',   # Crimson
            'trade': '#FFD700',  # Gold
            'spread': '#4169E1'  # Royal Blue
        }
    
    def plot_order_book_depth(self, buy_depth, sell_depth, title="Order Book Depth"):
        """Plot order book depth chart"""
        fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(12, 8))
        
        # Buy orders (left side)
        if buy_depth:
            buy_prices, buy_quantities = zip(*buy_depth)
            ax1.barh(range(len(buy_prices)), buy_quantities, color=self.colors['buy'], alpha=0.7)
            ax1.set_yticks(range(len(buy_prices)))
            ax1.set_yticklabels([f'${p:.2f}' for p in buy_prices])
            ax1.set_xlabel('Quantity')
            ax1.set_title('Buy Orders')
            ax1.grid(True, alpha=0.3)
        
        # Sell orders (right side)
        if sell_depth:
            sell_prices, sell_quantities = zip(*sell_depth)
            ax2.barh(range(len(sell_prices)), sell_quantities, color=self.colors['sell'], alpha=0.7)
            ax2.set_yticks(range(len(sell_prices)))
            ax2.set_yticklabels([f'${p:.2f}' for p in sell_prices])
            ax2.set_xlabel('Quantity')
            ax2.set_title('Sell Orders')
            ax2.grid(True, alpha=0.3)
        
        plt.suptitle(title, fontsize=16, fontweight='bold')
        plt.tight_layout()
        return fig
    
    def plot_trade_timeline(self, trades, title="Trade Execution Timeline"):
        """Plot trade execution over time"""
        if not trades:
            print("No trades to plot")
            return None
        
        fig, ax = plt.subplots(figsize=(14, 6))
        
        # Convert timestamps to datetime
        timestamps = [datetime.fromisoformat(t['timestamp'].replace('Z', '+00:00')) for t in trades]
        prices = [t['price'] for t in trades]
        quantities = [t['quantity'] for t in trades]
        
        # Scatter plot with size proportional to quantity
        scatter = ax.scatter(timestamps, prices, s=[q*2 for q in quantities], 
                           c=quantities, cmap='viridis', alpha=0.7, edgecolors='black')
        
        ax.set_xlabel('Time')
        ax.set_ylabel('Trade Price ($)')
        ax.set_title(title)
        ax.grid(True, alpha=0.3)
        
        # Add colorbar
        cbar = plt.colorbar(scatter, ax=ax)
        cbar.set_label('Trade Quantity')
        
        plt.xticks(rotation=45)
        plt.tight_layout()
        return fig
    
    def plot_performance_metrics(self, metrics, title="Performance Analysis"):
        """Plot performance metrics"""
        fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 10))
        
        # Orders per second
        ax1.plot(metrics['timestamps'], metrics['orders_per_second'], 
                color=self.colors['buy'], linewidth=2)
        ax1.set_title('Orders Processed per Second')
        ax1.set_ylabel('Orders/sec')
        ax1.grid(True, alpha=0.3)
        
        # Latency
        ax2.plot(metrics['timestamps'], metrics['latency_ms'], 
                color=self.colors['sell'], linewidth=2)
        ax2.set_title('Average Latency')
        ax2.set_ylabel('Latency (ms)')
        ax2.grid(True, alpha=0.3)
        
        # Memory usage
        ax3.plot(metrics['timestamps'], metrics['memory_mb'], 
                color=self.colors['trade'], linewidth=2)
        ax3.set_title('Memory Usage')
        ax3.set_ylabel('Memory (MB)')
        ax3.grid(True, alpha=0.3)
        
        # Trade volume
        ax4.bar(range(len(metrics['trade_volume'])), metrics['trade_volume'], 
               color=self.colors['spread'], alpha=0.7)
        ax4.set_title('Trade Volume Distribution')
        ax4.set_ylabel('Volume')
        ax4.grid(True, alpha=0.3)
        
        plt.suptitle(title, fontsize=16, fontweight='bold')
        plt.tight_layout()
        return fig
    
    def plot_spread_analysis(self, spreads, title="Bid-Ask Spread Analysis"):
        """Plot bid-ask spread over time"""
        fig, ax = plt.subplots(figsize=(12, 6))
        
        timestamps = [datetime.fromisoformat(s['timestamp'].replace('Z', '+00:00')) for s in spreads]
        spread_values = [s['spread'] for s in spreads]
        
        ax.plot(timestamps, spread_values, color=self.colors['spread'], linewidth=2)
        ax.fill_between(timestamps, spread_values, alpha=0.3, color=self.colors['spread'])
        
        ax.set_xlabel('Time')
        ax.set_ylabel('Spread ($)')
        ax.set_title(title)
        ax.grid(True, alpha=0.3)
        
        plt.xticks(rotation=45)
        plt.tight_layout()
        return fig
    
    def create_dashboard(self, order_book_data, trades_data, metrics_data):
        """Create comprehensive dashboard"""
        fig = plt.figure(figsize=(20, 12))
        
        # Create grid layout
        gs = fig.add_gridspec(3, 4, hspace=0.3, wspace=0.3)
        
        # Order book depth
        ax1 = fig.add_subplot(gs[0, :2])
        buy_depth = order_book_data.get('buy_depth', [])
        sell_depth = order_book_data.get('sell_depth', [])
        
        if buy_depth:
            buy_prices, buy_quantities = zip(*buy_depth)
            ax1.barh(range(len(buy_prices)), buy_quantities, color=self.colors['buy'], alpha=0.7)
            ax1.set_title('Buy Orders')
        
        # Trade timeline
        ax2 = fig.add_subplot(gs[0, 2:])
        if trades_data:
            timestamps = [datetime.fromisoformat(t['timestamp'].replace('Z', '+00:00')) for t in trades_data]
            prices = [t['price'] for t in trades_data]
            ax2.scatter(timestamps, prices, alpha=0.7, color=self.colors['trade'])
            ax2.set_title('Trade Timeline')
        
        # Performance metrics
        ax3 = fig.add_subplot(gs[1, :2])
        if metrics_data:
            ax3.plot(metrics_data['timestamps'], metrics_data['orders_per_second'], 
                    color=self.colors['buy'])
            ax3.set_title('Orders/Second')
        
        # Spread analysis
        ax4 = fig.add_subplot(gs[1, 2:])
        if 'spreads' in metrics_data:
            ax4.plot(metrics_data['timestamps'], metrics_data['spreads'], 
                    color=self.colors['spread'])
            ax4.set_title('Bid-Ask Spread')
        
        # Statistics
        ax5 = fig.add_subplot(gs[2, :])
        stats_text = f"""
        Total Orders: {order_book_data.get('total_orders', 0)}
        Total Trades: {len(trades_data)}
        Total Volume: {sum(t['quantity'] for t in trades_data)}
        Best Bid: ${order_book_data.get('best_bid', 0):.2f}
        Best Ask: ${order_book_data.get('best_ask', 0):.2f}
        Spread: ${order_book_data.get('spread', 0):.2f}
        """
        ax5.text(0.1, 0.5, stats_text, fontsize=12, verticalalignment='center')
        ax5.set_title('Order Book Statistics')
        ax5.axis('off')
        
        plt.suptitle('Real-Time Stock Market Order Book Dashboard', fontsize=20, fontweight='bold')
        return fig

def main():
    parser = argparse.ArgumentParser(description='Order Book Visualization Tool')
    parser.add_argument('--scenario', choices=['normal', 'volatile', 'trending', 'hft'], 
                       default='normal', help='Market scenario to generate')
    parser.add_argument('--num-orders', type=int, default=1000, help='Number of orders to generate')
    parser.add_argument('--output', default='data/sample_orders.csv', help='Output CSV file')
    parser.add_argument('--visualize', action='store_true', help='Generate visualizations')
    
    args = parser.parse_args()
    
    # Generate orders
    generator = OrderGenerator()
    scenarios = generator.generate_market_scenarios()
    orders = scenarios[args.scenario]
    
    # Save to CSV
    generator.save_orders_to_csv(orders, args.output)
    
    if args.visualize:
        # Create sample data for visualization
        visualizer = OrderBookVisualizer()
        
        # Sample order book data
        order_book_data = {
            'buy_depth': [(99.50, 100), (99.25, 150), (99.00, 200)],
            'sell_depth': [(100.25, 120), (100.50, 180), (100.75, 90)],
            'best_bid': 99.50,
            'best_ask': 100.25,
            'spread': 0.75,
            'total_orders': len(orders)
        }
        
        # Sample trades data
        trades_data = [
            {'timestamp': '2024-01-01T10:00:00', 'price': 100.00, 'quantity': 50},
            {'timestamp': '2024-01-01T10:01:00', 'price': 100.25, 'quantity': 75},
            {'timestamp': '2024-01-01T10:02:00', 'price': 99.75, 'quantity': 100},
        ]
        
        # Sample metrics data
        metrics_data = {
            'timestamps': [datetime.now() - timedelta(minutes=i) for i in range(10, 0, -1)],
            'orders_per_second': [100, 120, 95, 110, 105, 130, 115, 125, 140, 135],
            'latency_ms': [0.5, 0.6, 0.4, 0.7, 0.5, 0.8, 0.6, 0.7, 0.9, 0.8],
            'memory_mb': [50, 52, 48, 55, 50, 58, 53, 56, 60, 57],
            'trade_volume': [1000, 1200, 800, 1500, 1100, 1800, 1300, 1600, 2000, 1700],
            'spreads': [0.75, 0.80, 0.70, 0.85, 0.75, 0.90, 0.80, 0.85, 0.95, 0.85]
        }
        
        # Generate visualizations
        print("Generating visualizations...")
        
        # Order book depth
        depth_fig = visualizer.plot_order_book_depth(
            order_book_data['buy_depth'], 
            order_book_data['sell_depth']
        )
        depth_fig.savefig('docs/order_book_depth.png', dpi=300, bbox_inches='tight')
        
        # Trade timeline
        timeline_fig = visualizer.plot_trade_timeline(trades_data)
        if timeline_fig:
            timeline_fig.savefig('docs/trade_timeline.png', dpi=300, bbox_inches='tight')
        
        # Performance metrics
        perf_fig = visualizer.plot_performance_metrics(metrics_data)
        perf_fig.savefig('docs/performance_metrics.png', dpi=300, bbox_inches='tight')
        
        # Spread analysis
        spread_fig = visualizer.plot_spread_analysis(
            [{'timestamp': t.isoformat(), 'spread': s} for t, s in zip(metrics_data['timestamps'], metrics_data['spreads'])]
        )
        spread_fig.savefig('docs/spread_analysis.png', dpi=300, bbox_inches='tight')
        
        # Dashboard
        dashboard_fig = visualizer.create_dashboard(order_book_data, trades_data, metrics_data)
        dashboard_fig.savefig('docs/dashboard.png', dpi=300, bbox_inches='tight')
        
        print("Visualizations saved to docs/ directory")
        plt.show()

if __name__ == "__main__":
    main()
