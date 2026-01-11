# Experiment: How Often Do We Resize?

## Question
As we insert elements, when do resize operations occur? What's the pattern?

## Data Collection

### Setup
Push elements one at a time, record when resize happens.

```cpp
for (int i = 1; i <= 1000; i++) {
    size_t old_cap = capacity;
    arr.push_back(i);
    if (capacity != old_cap) {
        cout << "Resize at element " << i 
             << ": " << old_cap << " → " << capacity << "\n";
    }
}
```

## Results: 2x Growth

```
Element  | Old Cap | New Cap | Reason
---------|---------|---------|----------
1        | 0       | 1       | Initial
2        | 1       | 2       | Capacity full
3        | 2       | 4       | Capacity full
5        | 4       | 8       | Capacity full
9        | 8       | 16      | Capacity full
17       | 16      | 32      | Capacity full
33       | 32      | 64      | Capacity full
65       | 64      | 128     | Capacity full
129      | 128     | 256     | Capacity full
257      | 256     | 512     | Capacity full
513      | 512     | 1024    | Capacity full
```

**Pattern**: Resize at positions 2, 4, 8, 16, 32, 64, 128, 256, 512, ...
= Powers of 2 = $2^1, 2^2, 2^3, ..., 2^k$

## Results: 1.5x Growth

```
Element  | Old Cap | New Cap | Reason
---------|---------|---------|----------
1        | 0       | 1       | Initial
2        | 1       | 2       | 1.5×1 ≈ 2
3        | 2       | 3       | 1.5×2 = 3
5        | 3       | 5       | 1.5×3 ≈ 5
8        | 5       | 8       | 1.5×5 ≈ 8
12       | 8       | 12      | 1.5×8 = 12
18       | 12      | 18      | 1.5×12 = 18
27       | 18      | 27      | 1.5×18 = 27
41       | 27      | 41      | 1.5×27 ≈ 41
62       | 41      | 62      | 1.5×41 ≈ 62
93       | 62      | 93      | 1.5×62 ≈ 93
140      | 93      | 140     | 1.5×93 ≈ 140
```

**Pattern**: Each resize increases capacity by factor 1.5
Positions are denser: more resizes overall

## Histogram: Resize Frequency

```
For 1,000,000 insertions with 2x growth:

Resize Count
┌─────────────────────────────────────┐
│ █ (1 resize)                        │
│ █ █ (1 at each power of 2)          │
│ █ █ █                               │
│ █ █ █ █                             │
│ █ █ █ █ █                           │
│ █ █ █ █ █ █                         │
│ █ █ █ █ █ █ █                       │
│ █ █ █ █ █ █ █ █                     │
│ █ █ █ █ █ █ █ █ █                   │
│ █ █ █ █ █ █ █ █ █ █                 │
│ █ █ █ █ █ █ █ █ █ █ █               │
│ █ █ █ █ █ █ █ █ █ █ █ █             │
│ █ █ █ █ █ █ █ █ █ █ █ █ █           │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █         │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █       │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █     │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █   │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ │
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █
│ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █
└─────────────────────────────────────┘
  2  4  8 16 32 64...256...512...1M
     Element number (log scale)
```

## Key Insight: Exponential Spacing

The resize positions form a **geometric sequence**. The distance between resizes grows exponentially:

```
2x Growth:
Distance between resizes: 2, 4, 8, 16, 32, 64, 128, ...
Each distance is 2× the previous!

This is WHY amortized O(1) works:
- First 2 elements: 1 resize
- Next 4 elements: 1 resize
- Next 8 elements: 1 resize
- Next 16 elements: 1 resize
- ...
- Next n elements: O(log n) resizes total
```

## Cumulative Resize Cost

```
Cumulative Work (copies)
┌────────────────────────────────────┐
│                                   ╱│
│                                ╱  │
│                             ╱    │
│                          ╱      │
│                       ╱        │
│                    ╱          │
│                 ╱            │
│              ╱              │
│           ╱                │
│        ╱                  │
│     ╱                    │
│  ╱                      │
│╱                       │
└────────────────────────────────────┘
0                              1M
    Elements Inserted

Linear growth = O(1) amortized!
(Not quadratic, thanks to exponential spacing)
```

## Comparison: 2x vs 1.5x Resize Count

For n = 1,000,000:

**2x growth**:
- Total resizes: 20
- Resize events are: 2, 4, 8, 16, ..., 524288, 1048576
- Very sparse as n grows

**1.5x growth**:
- Total resizes: 34
- Resize events more densely packed
- ~1.7× more resizes than 2x

```
Why? log₂(1M) ≈ 20, log₁.₅(1M) ≈ 34
```

## Practical Significance

### Real-Time Applications
If you care about max pause time:
- 2x: 20 worst-case operations of O(n)
- 1.5x: 34 worst-case operations

**2x is better for latency-sensitive work!**

### Embedded Systems
If you know final size in advance:
```cpp
arr.reserve(expected_size);  // Pre-allocate
// No resizes needed!
```

## Summary

1. **Resizes follow exponential spacing** with growth factor g
2. **Total resizes = O(log n)** for any constant g > 1
3. **Work per resize = O(current size)** at each resize
4. **Combined: O(n) total work** over all resizes
5. **Amortized: O(1) per operation**

The exponential spacing is the key to amortized O(1)!