# Performance Visualization Guide

## Overview

The project includes a Python script that generates graphs comparing **experimental performance** with **theoretical complexity predictions**. This allows you to visually validate that the implementation matches the expected O(log K), O(1), and O(K) complexities.

---

## Quick Start

```bash
# Run performance tests and generate graphs
make visualize
```

This will:

1. Build the performance test executable
2. Run all performance tests
3. Export data to `performance_data.csv`
4. Generate 3 PNG graphs

---

## Structure Comparison Graphs

```bash
# Generate comparison graphs for BST vs Max Heap vs Min-Max Heap
make compare
```

This will generate **6 comparison PNG graphs**:

| Graph | Description |
|-------|-------------|
| `comparison_insert_time.png` | Insert operation comparison |
| `comparison_getmin_time.png` | GetMin comparison (shows Min-Max Heap wins!) |
| `comparison_getmax_time.png` | GetMax comparison |
| `comparison_space.png` | Space complexity comparison |
| `comparison_overview.png` | Complete overview with table |
| `comparison_winner_table.png` | Summary showing Min-Max Heap as winner |

---

## Requirements

**Python 3** with the following packages:

- pandas
- matplotlib
- numpy

### Installation

```bash
# Ubuntu/Debian
sudo apt-get install python3-pandas python3-matplotlib python3-numpy

# Or using pip
pip3 install pandas matplotlib numpy
```

---

## Generated Graphs

### 1. `time_complexity.png`

**Time Complexity Analysis** - 4 subplots:

- **insert() Operation**: Experimental vs Theoretical O(log K)
- **extractMax() Operation**: Experimental vs Theoretical O(log K)
- **getMax() Operation**: Experimental vs Theoretical O(1)
- **Time/log₂(K) Ratio**: Validates O(log K) by showing constant ratio

**What to look for:**

- Experimental data should closely follow theoretical curves
- For O(log K) operations, the ratio should remain approximately constant
- For O(1) operations, time should be flat regardless of heap size

### 2. `space_complexity.png`

**Space Complexity Analysis** - 2 subplots:

- **Absolute Space Usage**: Shows total bytes vs heap capacity
- **Bytes per Element**: Should be constant, confirming O(K)

**What to look for:**

- Linear relationship between capacity and space (log-log plot)
- Constant bytes per element (~16 bytes for Post struct)
- Confirms O(K) space complexity

### 3. `combined_analysis.png`

**Complete Performance Overview** - 4 subplots:

- **All Operations Comparison**: Time for all operations on one graph
- **Memory Usage**: Space consumption in KB
- **Complexity Validation Table**: Summary with checkmarks
- **Performance Metrics**: Key statistics

**What to look for:**

- Clear separation between O(log K) and O(1) operations
- Validation checkmarks (✓) for all operations
- Performance metrics matching theoretical predictions

---

## Understanding the Results

### Time Complexity Validation

**For O(log K) operations (insert, extractMax, extractMin):**

If the operation truly has O(log K) complexity, then:

```
Time(K) = c × log₂(K)
```

Therefore:

```
Time(K) / log₂(K) = c (constant)
```

**Validation:** The ratio Time/log₂(K) should remain approximately constant across different heap sizes.

**For O(1) operations (getMax, getMin):**

Time should be constant regardless of heap size K.

**Validation:** The time should be flat (horizontal line) on the graph.

### Space Complexity Validation

**For O(K) space:**

Space should grow linearly with capacity:

```
Space(K) = c × K
```

Therefore:

```
Space(K) / K = c (constant bytes per element)
```

**Validation:** Bytes per element should remain constant (~16 bytes for Post struct).

---

## Data Export

Performance data is exported to `performance_data.csv` with the following columns:

| Column        | Description                                 |
|:------------- |:------------------------------------------- |
| `test_type`   | Operation name (insert, extractMax, getMax) |
| `size`        | Heap capacity (K)                           |
| `time_us`     | Average time in microseconds                |
| `space_bytes` | Total space in bytes                        |
| `log_k`       | log₂(K) for complexity analysis             |
| `k_value`     | Same as size (for reference)                |

You can use this CSV file for your own analysis or import it into Excel/Google Sheets.

---

## Interpreting Deviations

### Small Deviations (Expected)

- **System noise**: OS scheduling, cache effects
- **Measurement precision**: Microsecond timing has inherent variance
- **Small sample sizes**: More iterations = more accurate averages

### Large Deviations (Investigate)

If experimental results significantly deviate from theoretical:

1. **Check implementation**: May have bugs or inefficiencies
2. **Review algorithm**: Ensure correct complexity analysis
3. **Consider constants**: Big-O hides constant factors
4. **System effects**: Memory allocation, cache misses

---

## Example Output

```
SPACE COMPLEXITY TEST
Expected Complexity: O(K)
-------------------------------------------------------------
Capacity (K) Actual Bytes         Bytes/K              Theoretical O(K)    
-------------------------------------------------------------
100          1616                 16.16                1600                
500          8016                 16.03                8000                
1000         16016                16.02                16000               
5000         80016                16.00                80000               
10000        160016               16.00                160000              
50000        800016               16.00                800000              
100000       1600016              16.00                1600000             

Analysis: If Bytes/K remains relatively constant,
          it confirms O(K) space complexity.
          The heap uses approximately 16 bytes per element.
```

**Interpretation:** Bytes/K is constant at 16.00, confirming O(K) space complexity. ✓

---

## Customization

You can modify `visualize.py` to:

- Change graph styles and colors
- Add more test types
- Adjust theoretical curves
- Export different formats (PDF, SVG)
- Create custom analyses

---

## Troubleshooting

### "Error: performance_data.csv not found"

**Solution:** Run `make performance` first to generate the data.

### "ModuleNotFoundError: No module named 'pandas'"

**Solution:** Install required Python packages:

```bash
pip3 install pandas matplotlib numpy
```

### Graphs look incorrect

**Solution:** 

1. Delete old data: `rm performance_data.csv *.png`
2. Regenerate: `make visualize`

---

## References

- **Theoretical Complexity**: See `docs/1_complexity_analysis.md`
- **Experimental Protocol**: See `docs/5_experimental_validation_protocol.md`
- **Relating Tests to Theory**: See `docs/6_relating_tests_to_complexity.md`

---
