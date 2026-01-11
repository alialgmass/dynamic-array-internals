# Dynamic Arrays: Low-Level Implementation & Amortized Analysis

Dynamic arrays (like C++ `vector`, Java `ArrayList`, Python `list`) provide array-like access with automatic resizing. This guide breaks down the implementation details and cost analysis.

## Quick Navigation

- **[Memory Layout](docs/memory-layout.md)** - How arrays are stored in memory
- **[Resize Costs](docs/resize-cost.md)** - Understanding amortized complexity
- **[Growth Factors](docs/growth-factor.md)** - Comparing 2x vs 1.5x strategies
- **[Experiments](experiments/)** - Empirical analysis and measurements

## Problem Definition

A dynamic array must support:
1. **O(1) random access** - `arr[i]` in constant time
2. **O(1) amortized append** - Add elements efficiently on average
3. **Automatic resizing** - Grow without manual intervention

The challenge: How to achieve fast append while maintaining contiguous memory for O(1) indexing?

## Memory Model

```
struct DynamicArray {
    void* data;      // Pointer to heap array
    size_t size;     // Current elements
    size_t capacity; // Allocated space
};
```

**Invariant**: `size ≤ capacity` always holds.

## Resize Strategy

When `size == capacity`:
1. Allocate new memory (size = capacity × growth_factor)
2. Copy all existing elements to new location
3. Free old memory
4. Insert new element

**Cost per resize**: O(n) where n is current size.

## Amortized Analysis

Despite expensive individual resizes, the **average cost per insertion is O(1)** because resizes happen exponentially less frequently.

See [Resize Costs](docs/resize-cost.md) for detailed mathematical proof.