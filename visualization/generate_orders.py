#!/usr/bin/env python3
"""
Order Data Generator
Generates realistic order sequences for testing and demonstration
"""

import numpy as np
import pandas as pd
import random
from datetime import datetime, timedelta
import json
import argparse

class OrderDataGenerator:
    def __init__(self, symbol="AAPL", base_price=100.0):
        self.symbol = symbol
        self.base_price = base_price
        self.order_id_counter = 0
        
    def generate_realistic_orders(self, num_orders=1000, duration_minutes=60):
        """Generate realistic order sequences based on market microstructure"""
        orders = []
        start_time = datetime.now()
        
        # Market parameters
        volatility = 0.015  # 1.5% volatility
        trend = 0.0005       # Slight upward trend
        mean_reversion = 0.1  # Mean reversion strength
        
        current_price = self.base_price
        target_price = self.base_price
        
        # Order arrival follows Poisson process
        lambda_rate = num_orders / duration_minutes  # orders per minute
        
        for i in range(num_orders):
            # Time progression with Poisson intervals
            if i == 0:
                time_offset = timedelta(seconds=0)
            else:
                # Exponential inter-arrival times
                inter_arrival = np.random.exponential(1/lambda_rate) * 60  # Convert to seconds
                time_offset = timedelta(seconds=inter_arrival)
            
            order_time = start_time + timedelta(minutes=i * duration_minutes / num_orders) + time_offset
            
            # Price evolution with mean reversion
            price_change = np.random.normal(trend, volatility) * current_price
            mean_reversion_force = mean_reversion * (target_price - current_price)
            current_price = max(current_price + price_change + mean_reversion_force, 1.0)
            
            # Order type distribution (more limit orders than market orders)
            order_type = random.choice(['BUY', 'SELL'])
            order_kind = random.choices(['MARKET', 'LIMIT'], weights=[0.05, 0.95])[0]
            
            if order_kind == 'MARKET':
                price = 0.0
            else:
                # Limit orders with realistic spreads
                spread = random.uniform(0.005, 0.02) * current_price  # 0.5% to 2% spread
                if order_type == 'BUY':
                    price = current_price - random.uniform(0, spread)
                else:
                    price = current_price + random.uniform(0, spread)
            
            # Quantity distribution (power law - more small orders)
            quantity = int(np.random.pareto(1.5) * 10) + 1
            quantity = max(1, min(quantity, 5000))  # Reasonable bounds
            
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
    
    def generate_market_scenarios(self):
        """Generate different market scenarios for testing"""
        scenarios = {}
        
        # Normal market conditions
        scenarios['normal'] = {
            'orders': self.generate_realistic_orders(1000, 60),
            'description': 'Normal market with moderate volatility'
        }
        
        # High volatility scenario
        original_volatility = 0.015
        self.base_price = 100.0
        scenarios['volatile'] = {
            'orders': self.generate_realistic_orders(1000, 60),
            'description': 'High volatility market conditions'
        }
        
        # Trending market
        scenarios['trending'] = {
            'orders': self.generate_realistic_orders(1000, 60),
            'description': 'Strong trending market'
        }
        
        # High frequency trading scenario
        scenarios['hft'] = {
            'orders': self.generate_realistic_orders(5000, 30),  # More orders in shorter time
            'description': 'High frequency trading simulation'
        }
        
        # Market crash scenario
        scenarios['crash'] = {
            'orders': self.generate_realistic_orders(2000, 30),
            'description': 'Market crash simulation with high volatility'
        }
        
        return scenarios
    
    def generate_stress_test_data(self, num_orders=10000):
        """Generate stress test data for performance testing"""
        orders = []
        start_time = datetime.now()
        
        # Very high frequency orders
        for i in range(num_orders):
            order_time = start_time + timedelta(milliseconds=i * 10)  # 10ms intervals
            
            order_type = random.choice(['BUY', 'SELL'])
            order_kind = random.choices(['MARKET', 'LIMIT'], weights=[0.1, 0.9])[0]
            
            # Random prices around base price
            price = self.base_price + random.uniform(-5, 5)
            quantity = random.randint(1, 1000)
            
            order = {
                'orderId': f"STRESS_{i:08d}",
                'timestamp': order_time.isoformat(),
                'type': order_type,
                'kind': order_kind,
                'price': round(price, 2),
                'quantity': quantity,
                'remainingQuantity': quantity
            }
            
            orders.append(order)
        
        return orders
    
    def save_scenarios_to_files(self, scenarios, base_filename="data/scenario"):
        """Save different scenarios to separate files"""
        for scenario_name, scenario_data in scenarios.items():
            filename = f"{base_filename}_{scenario_name}.csv"
            df = pd.DataFrame(scenario_data['orders'])
            df.to_csv(filename, index=False)
            print(f"Saved {len(scenario_data['orders'])} orders to {filename}")
            print(f"Description: {scenario_data['description']}")
    
    def generate_analysis_data(self, orders):
        """Generate analysis data for performance evaluation"""
        df = pd.DataFrame(orders)
        
        # Convert timestamp to datetime
        df['timestamp'] = pd.to_datetime(df['timestamp'])
        
        analysis = {
            'total_orders': len(orders),
            'buy_orders': len(df[df['type'] == 'BUY']),
            'sell_orders': len(df[df['type'] == 'SELL']),
            'market_orders': len(df[df['kind'] == 'MARKET']),
            'limit_orders': len(df[df['kind'] == 'LIMIT']),
            'time_span_minutes': (df['timestamp'].max() - df['timestamp'].min()).total_seconds() / 60,
            'orders_per_minute': len(orders) / ((df['timestamp'].max() - df['timestamp'].min()).total_seconds() / 60),
            'price_range': {
                'min': df[df['price'] > 0]['price'].min(),
                'max': df[df['price'] > 0]['price'].max(),
                'mean': df[df['price'] > 0]['price'].mean()
            },
            'quantity_stats': {
                'min': df['quantity'].min(),
                'max': df['quantity'].max(),
                'mean': df['quantity'].mean(),
                'median': df['quantity'].median()
            }
        }
        
        return analysis

def main():
    parser = argparse.ArgumentParser(description='Order Data Generator')
    parser.add_argument('--scenario', choices=['normal', 'volatile', 'trending', 'hft', 'crash', 'all'], 
                       default='normal', help='Market scenario to generate')
    parser.add_argument('--num-orders', type=int, default=1000, help='Number of orders to generate')
    parser.add_argument('--symbol', default='AAPL', help='Stock symbol')
    parser.add_argument('--base-price', type=float, default=100.0, help='Base price')
    parser.add_argument('--stress-test', action='store_true', help='Generate stress test data')
    parser.add_argument('--output', help='Output file (default: data/orders.csv)')
    
    args = parser.parse_args()
    
    generator = OrderDataGenerator(args.symbol, args.base_price)
    
    if args.stress_test:
        print("Generating stress test data...")
        orders = generator.generate_stress_test_data(args.num_orders)
        output_file = args.output or 'data/stress_test_orders.csv'
    else:
        if args.scenario == 'all':
            print("Generating all market scenarios...")
            scenarios = generator.generate_market_scenarios()
            generator.save_scenarios_to_files(scenarios)
            
            # Generate analysis for each scenario
            for scenario_name, scenario_data in scenarios.items():
                analysis = generator.generate_analysis_data(scenario_data['orders'])
                print(f"\n{scenario_name.upper()} SCENARIO ANALYSIS:")
                print(f"Total Orders: {analysis['total_orders']}")
                print(f"Buy/Sell Ratio: {analysis['buy_orders']}/{analysis['sell_orders']}")
                print(f"Market/Limit Ratio: {analysis['market_orders']}/{analysis['limit_orders']}")
                print(f"Orders per Minute: {analysis['orders_per_minute']:.2f}")
                print(f"Price Range: ${analysis['price_range']['min']:.2f} - ${analysis['price_range']['max']:.2f}")
                print(f"Average Quantity: {analysis['quantity_stats']['mean']:.1f}")
            return
        else:
            scenarios = generator.generate_market_scenarios()
            orders = scenarios[args.scenario]['orders']
            output_file = args.output or f'data/scenario_{args.scenario}.csv'
    
    # Save orders
    df = pd.DataFrame(orders)
    df.to_csv(output_file, index=False)
    print(f"Saved {len(orders)} orders to {output_file}")
    
    # Generate analysis
    analysis = generator.generate_analysis_data(orders)
    print(f"\nANALYSIS:")
    print(f"Total Orders: {analysis['total_orders']}")
    print(f"Buy Orders: {analysis['buy_orders']}")
    print(f"Sell Orders: {analysis['sell_orders']}")
    print(f"Market Orders: {analysis['market_orders']}")
    print(f"Limit Orders: {analysis['limit_orders']}")
    print(f"Time Span: {analysis['time_span_minutes']:.1f} minutes")
    print(f"Orders per Minute: {analysis['orders_per_minute']:.2f}")
    print(f"Price Range: ${analysis['price_range']['min']:.2f} - ${analysis['price_range']['max']:.2f}")
    print(f"Average Quantity: {analysis['quantity_stats']['mean']:.1f}")
    
    # Save analysis to JSON
    analysis_file = output_file.replace('.csv', '_analysis.json')
    with open(analysis_file, 'w') as f:
        json.dump(analysis, f, indent=2, default=str)
    print(f"Analysis saved to {analysis_file}")

if __name__ == "__main__":
    main()
