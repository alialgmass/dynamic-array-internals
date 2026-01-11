# Comparing Growth Strategies

## Overview

The growth factor $g$ determines how much we expand when capacity is exceeded.

**Common strategies**:
- **2x growth**: $\text{new capacity} = \text{old capacity} \times 2$
- **1.5x growth**: $\text{new capacity} = \text{old capacity} \times 1.5$
- **Linear growth**: $\text{new capacity} = \text{old capacity} + k$ (rarely used, O(n²) amortized!)

## Comparison Table

| Metric | 2x | 1.5x | Notes |
|--------|-----|------|-------|
| **Resizes for n elements** | $\log_2 n$ | $\log_{1.5} n$ | 1.5x needs ~71% more resizes |
| **Max memory waste** | 50% | 33% | After resize, unused space |
| **Total copies** | $\leq 2n$ | $\leq 3n$ | Constant, but different |
| **Amortized insert** | O(1) | O(1) | Both constant |
| **Memory fragmentation** | Worse | Better | Freed blocks hard to reuse |
| **Cache behavior** | Better | Better | Both similar |
| **Implementation** | Easier | Slightly harder | 2x is bit shift |

## Mathematical Analysis

### 2x Growth - Memory Efficiency

Capacity sequence: $1, 2, 4, 8, 16, ..., 2^k$

After inserting to size n (where $2^{k-1} < n \leq 2^k$):
- Allocated capacity: $2^k$
- Wasted space: $2^k - n$
- Efficiency: $\frac{n}{2^k} \geq \frac{n}{2n} = 50\%$

```
n=10, capacity=16:
[●●●●●●●●●●○○○○○○]
Utilization: 62.5%

n=100, capacity=128:
Utilization: 78.1%

As n → ∞: Utilization → 50% average
```

### 1.5x Growth - Memory Efficiency

Capacity sequence: $1, 1.5, 2.25, 3.375, 5.0625, ..., 1.5^k$

After inserting to size n (where $1.5^{k-1} < n \leq 1.5^k$):
- Efficiency: $\frac{n}{1.5^k} \geq \frac{n}{1.5n} = 66.7\%$

```
n=10, capacity=13.5 (actually 14):
[●●●●●●●●●●○○○○]
Utilization: 71.4%

n=100, capacity=150:
Utilization: 66.7%

As n → ∞: Utilization → 66.7% average
```

## Amortized Cost Proof

For any constant growth factor $g > 1$:

$$\text{Total work} = \sum_{i=1}^{k} g^i = \frac{g(g^k-1)}{g-1} \leq \frac{g \cdot n}{g-1}$$

**Cost per insertion**: $\frac{\text{Total work}}{n} = \frac{g}{g-1}$

For different factors:
- $g = 2$: Cost = $\frac{2}{1} = 2$ units per insertion
- $g = 1.5$: Cost = $\frac{1.5}{0.5} = 3$ units per insertion
- $g = 1.1$: Cost = $\frac{1.1}{0.1} = 11$ units per insertion (worse!)
- $g = 1 + \epsilon$: Cost → $\infty$ (why $g > 1$ is critical)

## Which Should I Use?

### Use 2x Growth if:
- **Memory is abundant** (servers, modern devices)
- **Simplicity preferred** (bit shift: `capacity <<= 1`)
- **You want minimum resizes** (better for real-time systems)
- **C++ std::vector** uses ~2x (implementation-dependent)

### Use 1.5x Growth if:
- **Memory is scarce** (embedded systems, mobile)
- **Predictability matters** (slightly more consistent memory)
- **Garbage collection** might reuse freed blocks
- **Java ArrayList** uses 1.5x

### Never Use Linear Growth:
Linear growth $(\text{capacity} += k)$ leads to O(n²) amortized time!

```
With capacity += 1:
Resizes at: 1, 2, 3, 4, ..., n positions
Total copies: 1 + 2 + 3 + ... + n = n(n+1)/2 = O(n²)
Per insertion: O(n²)/n = O(n) amortized! ❌
```

## Practical Implementation

### 2x Growth (C++)
```cpp
void push_back(T elem) {
    if (size == capacity) {
        capacity = (capacity == 0) ? 1 : capacity << 1;  // capacity *= 2
        T* new_data = new T[capacity];
        std::move(data, data + size, new_data);
        delete[] data;
        data = new_data;
    }
    data[size++] = elem;
}
```

### 1.5x Growth (Java)
```java
void add(T elem) {
    if (size == capacity) {
        capacity = (capacity * 3) / 2 + 1;  // capacity *= 1.5
        T[] new_data = new T[capacity];
        System.arraycopy(data, 0, new_data, 0, size);
        data = new_data;
    }
    data[size++] = elem;
}
```

## Growth Factor Trade-offs

```
Growth Factor vs Cost Per Insertion
┌──────────────────────────────────────┐
│ 12│                                  │
│ 11│                      ●            │
│ 10│                    ●              │
│  9│                  ●                │
│  8│                ●                  │
│  7│              ●                    │
│  6│            ●                      │
│  5│          ●                        │
│  4│        ●                          │
│  3│      ●                            │
│  2│    ●                              │
│  1│  ●                                │
└──────────────────────────────────────┘
  1.0 1.2 1.4 1.6 1.8 2.0
        Growth Factor (g)
        
g → 1⁺: Cost → ∞ (must grow by constant proportion)
```

## Summary

- **2x**: Simpler, fewer resizes, more waste - **common choice**
- **1.5x**: Better memory efficiency, more resizes
- **Both O(1) amortized**
- **Linear growth: AVOID** (leads to O(n²))