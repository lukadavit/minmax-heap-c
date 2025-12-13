#!/usr/bin/env python3
"""
Performance Comparison Visualization: BST vs Max Heap vs Min-Max Heap

Generates comprehensive comparison graphs showing:
- Time complexity comparison for all common operations
- Space complexity comparison
- Theoretical complexity overlays
- Clear winner identification

Uses data from comparison_results.csv
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.gridspec import GridSpec
import matplotlib.patches as mpatches

# =============================================================================
# Configuration
# =============================================================================

COLORS = {
    'BST': '#e74c3c',           # Red
    'MaxHeap': '#3498db',       # Blue
    'MinMaxHeap': '#2ecc71'     # Green (Winner!)
}

MARKERS = {
    'BST': 's',           # Square
    'MaxHeap': '^',       # Triangle
    'MinMaxHeap': 'o'     # Circle
}

# Theoretical complexity labels
COMPLEXITY = {
    'BST': {
        'insert': 'O(log n) avg, O(n) worst',
        'getMin': 'O(log n) avg, O(n) worst',
        'getMax': 'O(log n) avg, O(n) worst',
        'space': 'O(n) - pointer overhead'
    },
    'MaxHeap': {
        'insert': 'O(log K)',
        'getMin': 'O(K) - linear scan!',
        'getMax': 'O(1)',
        'space': 'O(K) - array-based'
    },
    'MinMaxHeap': {
        'insert': 'O(log K)',
        'getMin': 'O(1) ✓',
        'getMax': 'O(1) ✓',
        'space': 'O(K) - array-based'
    }
}

# =============================================================================
# Data Loading
# =============================================================================

def load_comparison_data(filename='comparison_results.csv'):
    """Load comparison data from CSV file"""
    try:
        df = pd.read_csv(filename)
        print(f"✓ Loaded {len(df)} data points from {filename}")
        return df
    except FileNotFoundError:
        print(f"Error: {filename} not found.")
        return None

# =============================================================================
# Graph 1: Insert Time Comparison
# =============================================================================

def create_insert_comparison(df):
    """Create time comparison graph for insert operation"""
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6))
    fig.suptitle('INSERT Operation - Time Complexity Comparison', fontsize=16, fontweight='bold')
    
    insert_data = df[df['metric'] == 'insert']
    
    # Left: Linear scale
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = insert_data[insert_data['structure'] == structure]
        ax1.plot(data['size'], data['time_us'], 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=2, markersize=8, label=f'{structure}')
    
    # Add theoretical O(log K) reference line
    sizes = insert_data['size'].unique()
    log_ref = np.log2(sizes) * 0.01  # Scale factor
    ax1.plot(sizes, log_ref, '--', color='gray', alpha=0.5, linewidth=2, label='O(log K) reference')
    
    ax1.set_xlabel('Data Size (K)', fontsize=12)
    ax1.set_ylabel('Time (μs)', fontsize=12)
    ax1.set_title('Linear Scale', fontsize=12)
    ax1.legend(fontsize=10)
    ax1.grid(True, alpha=0.3)
    ax1.set_xscale('log')
    
    # Right: Growth rate analysis (Time / log2(K))
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = insert_data[insert_data['structure'] == structure]
        ratio = data['time_us'] / np.log2(data['size'])
        ax2.plot(data['size'], ratio, 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=2, markersize=8, label=f'{structure}')
    
    ax2.axhline(y=0.01, color='gray', linestyle='--', alpha=0.5, label='Constant = O(log K)')
    ax2.set_xlabel('Data Size (K)', fontsize=12)
    ax2.set_ylabel('Time / log₂(K) (μs)', fontsize=12)
    ax2.set_title('Complexity Validation: Constant = O(log K)', fontsize=12)
    ax2.legend(fontsize=10)
    ax2.grid(True, alpha=0.3)
    ax2.set_xscale('log')
    
    # Add winner badge
    ax1.annotate('All similar for insert()', xy=(0.5, 0.95), xycoords='axes fraction',
                fontsize=11, ha='center', color='darkgreen',
                bbox=dict(boxstyle='round', facecolor='lightgreen', alpha=0.7))
    
    plt.tight_layout()
    plt.savefig('comparison_insert_time.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_insert_time.png")
    plt.close()

# =============================================================================
# Graph 2: GetMin Time Comparison (Critical difference!)
# =============================================================================

def create_getmin_comparison(df):
    """Create time comparison graph for getMin operation - Critical difference!"""
    fig, ax = plt.subplots(figsize=(14, 8))
    
    getmin_data = df[df['metric'] == 'getMin']
    
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = getmin_data[getmin_data['structure'] == structure]
        label = f'{structure} - {COMPLEXITY[structure]["getMin"]}'
        ax.plot(data['size'], data['time_us'], 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=3, markersize=10, label=label)
    
    # Add theoretical curves
    sizes = getmin_data['size'].unique()
    # O(1) reference
    ax.axhline(y=0.002, color=COLORS['MinMaxHeap'], linestyle=':', alpha=0.5, linewidth=2)
    # O(log n) reference for BST
    log_ref = np.log2(sizes) * 0.0005
    ax.plot(sizes, log_ref, ':', color=COLORS['BST'], alpha=0.5, linewidth=2)
    
    ax.set_xlabel('Data Size (K)', fontsize=14)
    ax.set_ylabel('Time (μs)', fontsize=14)
    ax.set_title('getMin() Operation - CRITICAL DIFFERENCE\nMin-Max Heap = O(1), MaxHeap = O(K), BST = O(log n)', 
                fontsize=14, fontweight='bold')
    ax.legend(fontsize=11, loc='upper left')
    ax.grid(True, alpha=0.3)
    ax.set_xscale('log')
    
    # Winner badge
    ax.annotate('🏆 WINNER: Min-Max Heap\nO(1) constant time!', 
                xy=(0.75, 0.85), xycoords='axes fraction',
                fontsize=14, ha='center', fontweight='bold',
                bbox=dict(boxstyle='round,pad=0.5', facecolor='#2ecc71', alpha=0.8, edgecolor='darkgreen', linewidth=2))
    
    # Note about MaxHeap
    ax.annotate('⚠ MaxHeap getMin() is O(K)\nRequires linear scan!', 
                xy=(0.75, 0.65), xycoords='axes fraction',
                fontsize=11, ha='center', color='#c0392b',
                bbox=dict(boxstyle='round', facecolor='#ffcccc', alpha=0.8))
    
    plt.tight_layout()
    plt.savefig('comparison_getmin_time.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_getmin_time.png")
    plt.close()

# =============================================================================
# Graph 3: GetMax Time Comparison
# =============================================================================

def create_getmax_comparison(df):
    """Create time comparison graph for getMax operation"""
    fig, ax = plt.subplots(figsize=(14, 8))
    
    getmax_data = df[df['metric'] == 'getMax']
    
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = getmax_data[getmax_data['structure'] == structure]
        label = f'{structure} - {COMPLEXITY[structure]["getMax"]}'
        ax.plot(data['size'], data['time_us'], 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=3, markersize=10, label=label)
    
    # O(1) reference line
    ax.axhline(y=0.002, color='gray', linestyle=':', alpha=0.5, linewidth=2, label='O(1) reference')
    
    # O(log n) reference for BST
    sizes = getmax_data['size'].unique()
    log_ref = np.log2(sizes) * 0.0005
    ax.plot(sizes, log_ref, ':', color=COLORS['BST'], alpha=0.4, linewidth=2)
    
    ax.set_xlabel('Data Size (K)', fontsize=14)
    ax.set_ylabel('Time (μs)', fontsize=14)
    ax.set_title('getMax() Operation - Time Complexity Comparison\nMin-Max Heap & MaxHeap = O(1), BST = O(log n)', 
                fontsize=14, fontweight='bold')
    ax.legend(fontsize=11, loc='upper left')
    ax.grid(True, alpha=0.3)
    ax.set_xscale('log')
    
    # Winner badge (both heaps win)
    ax.annotate('✓ MaxHeap & Min-Max Heap\nboth O(1) for getMax()', 
                xy=(0.75, 0.85), xycoords='axes fraction',
                fontsize=12, ha='center',
                bbox=dict(boxstyle='round', facecolor='lightblue', alpha=0.8))
    
    # BST note
    ax.annotate('BST: O(log n) - must traverse right spine', 
                xy=(0.75, 0.65), xycoords='axes fraction',
                fontsize=10, ha='center', color='#c0392b',
                bbox=dict(boxstyle='round', facecolor='#ffe6e6', alpha=0.8))
    
    plt.tight_layout()
    plt.savefig('comparison_getmax_time.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_getmax_time.png")
    plt.close()

# =============================================================================
# Graph 4: Space Complexity Comparison
# =============================================================================

def create_space_comparison(df):
    """Create space complexity comparison graph"""
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6))
    fig.suptitle('SPACE Complexity Comparison - O(K) vs O(n) with Pointer Overhead', 
                fontsize=14, fontweight='bold')
    
    # Use insert metric data for space (any metric works, space is the same)
    space_data = df[df['metric'] == 'insert']
    
    # Left: Absolute space usage
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = space_data[space_data['structure'] == structure]
        label = f'{structure} - {COMPLEXITY[structure]["space"]}'
        ax1.plot(data['size'], data['space_bytes'], 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=2, markersize=8, label=label)
    
    # Theoretical O(K) lines
    sizes = space_data['size'].unique()
    ax1.plot(sizes, sizes * 16, '--', color='gray', alpha=0.5, linewidth=2, label='O(K) × 16 bytes')
    ax1.plot(sizes, sizes * 32, ':', color='gray', alpha=0.5, linewidth=2, label='O(K) × 32 bytes')
    
    ax1.set_xlabel('Data Size (K)', fontsize=12)
    ax1.set_ylabel('Space (bytes)', fontsize=12)
    ax1.set_title('Absolute Space Usage', fontsize=12)
    ax1.legend(fontsize=9, loc='upper left')
    ax1.grid(True, alpha=0.3)
    ax1.set_xscale('log')
    ax1.set_yscale('log')
    
    # Right: Bytes per element
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = space_data[space_data['structure'] == structure]
        bytes_per_elem = data['space_bytes'] / data['size']
        ax2.plot(data['size'], bytes_per_elem, 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=2, markersize=8, label=f'{structure}')
    
    ax2.axhline(y=16, color=COLORS['MinMaxHeap'], linestyle='--', alpha=0.7, linewidth=2, label='16 bytes (optimal)')
    ax2.axhline(y=32, color=COLORS['BST'], linestyle='--', alpha=0.7, linewidth=2, label='32 bytes (with pointers)')
    
    ax2.set_xlabel('Data Size (K)', fontsize=12)
    ax2.set_ylabel('Bytes per Element', fontsize=12)
    ax2.set_title('Space Efficiency - Lower is Better', fontsize=12)
    ax2.legend(fontsize=10)
    ax2.grid(True, alpha=0.3)
    ax2.set_xscale('log')
    
    # Winner badge
    ax2.annotate('🏆 Heaps win: array-based\n~16 bytes/element', 
                xy=(0.7, 0.3), xycoords='axes fraction',
                fontsize=11, ha='center',
                bbox=dict(boxstyle='round', facecolor='#2ecc71', alpha=0.7))
    
    ax2.annotate('BST: ~32 bytes/element\n(2 pointers overhead)', 
                xy=(0.7, 0.7), xycoords='axes fraction',
                fontsize=10, ha='center', color='#c0392b',
                bbox=dict(boxstyle='round', facecolor='#ffcccc', alpha=0.7))
    
    plt.tight_layout()
    plt.savefig('comparison_space.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_space.png")
    plt.close()

# =============================================================================
# Graph 5: Combined Overview with Theoretical Complexity
# =============================================================================

def create_overview_comparison(df):
    """Create comprehensive overview with all operations and theoretical complexity"""
    fig = plt.figure(figsize=(20, 14))
    gs = GridSpec(3, 3, figure=fig, hspace=0.35, wspace=0.3)
    
    fig.suptitle('Complete Performance Comparison: BST vs Max Heap vs Min-Max Heap\n'
                'Time & Space Complexity with Theoretical Analysis', 
                fontsize=16, fontweight='bold', y=0.98)
    
    # Row 1: Individual operation comparisons
    operations = ['insert', 'getMin', 'getMax']
    titles = [
        'insert() - All O(log K)',
        'getMin() - CRITICAL: MinMaxHeap O(1)!',
        'getMax() - Heaps O(1), BST O(log n)'
    ]
    
    for idx, (op, title) in enumerate(zip(operations, titles)):
        ax = fig.add_subplot(gs[0, idx])
        op_data = df[df['metric'] == op]
        
        for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
            data = op_data[op_data['structure'] == structure]
            ax.plot(data['size'], data['time_us'], 
                   marker=MARKERS[structure], color=COLORS[structure],
                   linewidth=2, markersize=6, label=structure)
        
        ax.set_xlabel('Size (K)', fontsize=10)
        ax.set_ylabel('Time (μs)', fontsize=10)
        ax.set_title(title, fontsize=11, fontweight='bold')
        ax.legend(fontsize=8)
        ax.grid(True, alpha=0.3)
        ax.set_xscale('log')
        
        # Highlight winner for getMin
        if op == 'getMin':
            ax.set_facecolor('#e8f8e8')
    
    # Row 2: Theoretical complexity validation
    ax4 = fig.add_subplot(gs[1, :2])
    
    # Plot Time/log(K) ratio for all operations and structures
    metrics = df['metric'].unique()
    x_positions = np.arange(len(metrics))
    width = 0.25
    
    for i, structure in enumerate(['BST', 'MaxHeap', 'MinMaxHeap']):
        ratios = []
        for metric in metrics:
            data = df[(df['structure'] == structure) & (df['metric'] == metric)]
            # Average ratio across all sizes
            avg_ratio = (data['time_us'] / np.log2(data['size'])).mean()
            ratios.append(avg_ratio)
        
        ax4.bar(x_positions + i*width, ratios, width, 
               label=structure, color=COLORS[structure], alpha=0.8)
    
    ax4.set_xlabel('Operation', fontsize=11)
    ax4.set_ylabel('Avg Time / log₂(K) (μs)', fontsize=11)
    ax4.set_title('Complexity Coefficient: Lower bars = More Efficient', fontsize=12, fontweight='bold')
    ax4.set_xticks(x_positions + width)
    ax4.set_xticklabels([m + '()' for m in metrics])
    ax4.legend(fontsize=10)
    ax4.grid(True, alpha=0.3, axis='y')
    
    # Row 2 right: Space comparison
    ax5 = fig.add_subplot(gs[1, 2])
    
    space_data = df[df['metric'] == 'insert']
    for structure in ['BST', 'MaxHeap', 'MinMaxHeap']:
        data = space_data[space_data['structure'] == structure]
        bytes_per_elem = data['space_bytes'] / data['size']
        ax5.plot(data['size'], bytes_per_elem, 
                marker=MARKERS[structure], color=COLORS[structure],
                linewidth=2, markersize=6, label=structure)
    
    ax5.axhline(y=16, color='green', linestyle='--', alpha=0.5, label='16 bytes (optimal)')
    ax5.set_xlabel('Size (K)', fontsize=10)
    ax5.set_ylabel('Bytes/Element', fontsize=10)
    ax5.set_title('Space Efficiency', fontsize=11, fontweight='bold')
    ax5.legend(fontsize=8)
    ax5.grid(True, alpha=0.3)
    ax5.set_xscale('log')
    
    # Row 3: Summary table
    ax6 = fig.add_subplot(gs[2, :])
    ax6.axis('off')
    
    # Create summary table data
    table_data = [
        ['Operation', 'BST', 'Max Heap', 'Min-Max Heap', 'Winner'],
        ['insert()', 'O(log n)', 'O(log K)', 'O(log K)', 'Tie'],
        ['getMax()', 'O(log n)', 'O(1) ✓', 'O(1) ✓', 'Heaps'],
        ['getMin()', 'O(log n)', 'O(K) ✗', 'O(1) ✓', '🏆 Min-Max Heap'],
        ['extractMax()', 'O(log n)', 'O(log K)', 'O(log K)', 'Tie'],
        ['extractMin()', 'O(log n)', 'O(K) ✗', 'O(log K) ✓', '🏆 Min-Max Heap'],
        ['Space', 'O(n) + ptrs', 'O(K)', 'O(K)', 'Heaps'],
        ['Total Score', '—', '3/7', '7/7', '🏆 Min-Max Heap']
    ]
    
    table = ax6.table(cellText=table_data[1:], colLabels=table_data[0],
                     loc='center', cellLoc='center',
                     colWidths=[0.18, 0.18, 0.18, 0.18, 0.22])
    
    table.auto_set_font_size(False)
    table.set_fontsize(11)
    table.scale(1, 2.2)
    
    # Style the table
    for i in range(len(table_data[0])):
        table[(0, i)].set_facecolor('#4472C4')
        table[(0, i)].set_text_props(weight='bold', color='white')
    
    # Highlight winner column
    for i in range(1, len(table_data)):
        if '🏆' in table_data[i][-1]:
            for j in range(len(table_data[0])):
                table[(i, j)].set_facecolor('#d4edda')
        if 'Min-Max Heap' in table_data[i][-1]:
            table[(i, 3)].set_facecolor('#90EE90')
            table[(i, 4)].set_facecolor('#90EE90')
    
    # Color code cells
    for i in range(1, len(table_data)):
        for j in range(1, 4):
            cell_text = table_data[i][j]
            if '✓' in cell_text:
                table[(i, j)].set_facecolor('#d4edda')
            elif '✗' in cell_text:
                table[(i, j)].set_facecolor('#f8d7da')
    
    plt.savefig('comparison_overview.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_overview.png")
    plt.close()

# =============================================================================
# Graph 6: Winner Summary Table
# =============================================================================

def create_winner_table(df):
    """Create a clear winner summary table as an image"""
    fig, ax = plt.subplots(figsize=(16, 10))
    ax.axis('off')
    
    # Title
    ax.text(0.5, 0.95, '🏆 PERFORMANCE COMPARISON WINNER: MIN-MAX HEAP 🏆', 
           transform=ax.transAxes, fontsize=20, fontweight='bold',
           ha='center', va='top', color='#155724',
           bbox=dict(boxstyle='round,pad=0.5', facecolor='#d4edda', edgecolor='#155724', linewidth=3))
    
    # Summary table
    table_data = [
        ['Criterion', 'BST', 'Max Heap', 'Min-Max Heap', 'Best'],
        ['━━━━━━━━━━', '━━━━━━━', '━━━━━━━━', '━━━━━━━━━━━', '━━━━━━━━━━━━━'],
        ['getMax() Time', 'O(log n)', 'O(1)', 'O(1)', 'Heaps ✓'],
        ['getMin() Time', 'O(log n)', 'O(K) ⚠', 'O(1)', 'Min-Max Heap ✓✓'],
        ['insert() Time', 'O(log n)*', 'O(log K)', 'O(log K)', 'Tie'],
        ['extractMax()', 'N/A', 'O(log K)', 'O(log K)', 'Tie'],
        ['extractMin()', 'N/A', 'O(K) ⚠', 'O(log K)', 'Min-Max Heap ✓✓'],
        ['Space Efficiency', '~32 B/elem', '~16 B/elem', '~16 B/elem', 'Heaps ✓'],
        ['Cache Locality', 'Poor', 'Excellent', 'Excellent', 'Heaps ✓'],
        ['Worst Case', 'O(n)!', 'Stable', 'Stable', 'Heaps ✓'],
        ['━━━━━━━━━━', '━━━━━━━', '━━━━━━━━', '━━━━━━━━━━━', '━━━━━━━━━━━━━'],
        ['TOTAL WINS', '0', '4', '7', '🏆 MIN-MAX HEAP']
    ]
    
    table = ax.table(cellText=table_data, loc='center', cellLoc='center',
                    colWidths=[0.22, 0.16, 0.18, 0.2, 0.22])
    
    table.auto_set_font_size(False)
    table.set_fontsize(12)
    table.scale(1, 2.5)
    
    # Style header
    for j in range(5):
        table[(0, j)].set_facecolor('#2c3e50')
        table[(0, j)].set_text_props(weight='bold', color='white', fontsize=13)
    
    # Style separator rows
    for j in range(5):
        table[(1, j)].set_facecolor('#ecf0f1')
        table[(10, j)].set_facecolor('#ecf0f1')
    
    # Highlight Min-Max Heap column
    for i in range(2, 10):
        table[(i, 3)].set_facecolor('#e8f8e8')
    
    # Highlight winner rows
    winner_rows = [3, 6]  # getMin and extractMin
    for row in winner_rows:
        for j in range(5):
            table[(row, j)].set_facecolor('#c8e6c9')
        table[(row, 3)].set_facecolor('#81c784')
        table[(row, 4)].set_facecolor('#81c784')
    
    # Style total row
    for j in range(5):
        table[(11, j)].set_facecolor('#27ae60')
        table[(11, j)].set_text_props(weight='bold', color='white', fontsize=14)
    
    # Add notes
    notes = """
    * BST O(log n) assumes balanced tree - worst case is O(n) for sorted input
    ⚠ MaxHeap getMin/extractMin requires O(K) linear scan - critical bottleneck!
    ✓✓ Min-Max Heap provides O(1) access to BOTH min and max - optimal for this problem
    """
    ax.text(0.5, 0.08, notes, transform=ax.transAxes, fontsize=10,
           ha='center', va='top', family='monospace',
           bbox=dict(boxstyle='round', facecolor='#fff3cd', alpha=0.8))
    
    plt.savefig('comparison_winner_table.png', dpi=300, bbox_inches='tight')
    print("✓ Generated: comparison_winner_table.png")
    plt.close()

# =============================================================================
# Main Function
# =============================================================================

def main():
    """Generate all comparison visualizations"""
    print("=" * 70)
    print("  BST vs Max Heap vs Min-Max Heap - Performance Comparison")
    print("  Generating comparison graphs with theoretical complexity...")
    print("=" * 70)
    
    # Load data
    df = load_comparison_data()
    if df is None:
        return
    
    print(f"\nStructures: {', '.join(df['structure'].unique())}")
    print(f"Metrics: {', '.join(df['metric'].unique())}")
    print(f"Sizes: {sorted(df['size'].unique())}")
    
    # Generate all graphs
    print("\nGenerating comparison graphs...")
    create_insert_comparison(df)
    create_getmin_comparison(df)
    create_getmax_comparison(df)
    create_space_comparison(df)
    create_overview_comparison(df)
    create_winner_table(df)
    
    print("\n" + "=" * 70)
    print("✓ All comparison graphs generated successfully!")
    print("\nGenerated files:")
    print("  1. comparison_insert_time.png  - Insert operation comparison")
    print("  2. comparison_getmin_time.png  - GetMin comparison (shows winner!)")
    print("  3. comparison_getmax_time.png  - GetMax comparison")
    print("  4. comparison_space.png        - Space complexity comparison")
    print("  5. comparison_overview.png     - Complete overview with table")
    print("  6. comparison_winner_table.png - Winner summary table")
    print("\n🏆 WINNER: Min-Max Heap - Optimal for Social Network Regulation!")
    print("=" * 70)

if __name__ == '__main__':
    main()
