# Understanding Amortized Resize Costs

## The Problem

Individual resize operations are expensive (O(n)), but amortized analysis shows the average cost is O(1).

## Detailed Cost Trace (2x Growth)

Starting with initial capacity = 1:

```
Insert 1: size=1, capacity=1
  Action: Store element (no resize needed yet)
  Cost: 1
  Total work so far: 1

Insert 2: size would be 2, capacity=1
  Action: RESIZE (1→2), copy 1 element, insert
  Cost: 1 (copy) + 1 (insert) = 2
  Total work so far: 1 + 2 = 3

Insert 3: size would be 3, capacity=2
  Action: RESIZE (2→4), copy 2 elements, insert
  Cost: 2 (copy) + 1 (insert) = 3
  Total work so far: 3 + 3 = 6

Insert 4: size would be 4, capacity=4
  Action: Just insert (no resize)
  Cost: 1
  Total work so far: 6 + 1 = 7

Insert 5: size would be 5, capacity=4
  Action: RESIZE (4→8), copy 4 elements, insert
  Cost: 4 (copy) + 1 (insert) = 5
  Total work so far: 7 + 5 = 12

Inserts 6-8: Just insert (no resize)
  Cost: 3 × 1 = 3
  Total work so far: 12 + 3 = 15

Insert 9: size would be 9, capacity=8
  Action: RESIZE (8→16), copy 8 elements, insert
  Cost: 8 (copy) + 1 (insert) = 9
  Total work so far: 15 + 9 = 24
```

## Mathematical Pattern

**Resizes occur at positions**: 2, 4, 8, 16, 32, ..., $2^k$

**Work for each resize**:
- At position $2^i$: Copy $2^{i-1}$ elements

$$\text{Total copies} = 1 + 2 + 4 + 8 + ... + 2^k$$

This is a **geometric series** with first term a=1 and ratio r=2:

$$\text{Sum} = \frac{2^{k+1} - 1}{2-1} = 2^{k+1} - 1$$

Since $2^k \leq n < 2^{k+1}$, we have:

$$\text{Total copies} \leq 2n - 1 = O(n)$$

## Amortized Cost Derivation

After n insertions:
- Total work performed: $\leq 2n$
- Number of operations: n
- Average cost per operation: $\frac{2n}{n} = 2 = O(1)$

**Conclusion**: Each insertion has **amortized constant time**, despite some operations costing O(n).

## Accounting Method

Another way to see this: charge each insertion a fixed amount.

```
Charge per insertion: $3

breakdown:
  $1 - actual insertion cost
  $2 - "credit" for future resize operations
```

When a resize happens at position n:
```
Resize cost: n units of work
Credits available: n × $2 = $2n
Credits used: $n (for copying)
Credits left: $n (available for next resize)
```

**The credits always cover future resizes!**

## Generalized Proof for Growth Factor g

For any growth factor $g > 1$ (grow to $g \times \text{capacity}$):

Resizes at: $g, g^2, g^3, ..., g^k$ (where $g^k \leq n$)

Total copies:
$$\text{Sum} = g + g^2 + g^3 + ... + g^k = \frac{g(g^k - 1)}{g-1} \leq \frac{g \cdot n}{g-1} = O(n)$$

Amortized cost per insertion: $\frac{O(n)}{n} = O(1)$

**This holds for any constant growth factor > 1!**

## 2x vs 1.5x Growth Factor

### 2x Growth
```
Worst-case memory waste: 50% (right after resize)
Number of resizes for n elements: log₂(n)
Total copies: ≤ 2n
```

### 1.5x Growth
```
Worst-case memory waste: 33% (right after resize)
Number of resizes for n elements: log₁.₅(n) ≈ 1.71 × log₂(n)
Total copies: ≤ 1.5n / 0.5 = 3n
```

**Both are O(1) amortized, but constants differ!**

## Visualization: Cost Per Operation

```
2x Growth - Individual Operation Costs
┌─────────────────────────────────────────┐
│ 9   ▓                                   │
│ 8   ▓                                   │
│ 7   ▓                                   │
│ 6   ▓                                   │
│ 5 █ █ ▓                                 │
│ 4 █ █ ▓                                 │
│ 3 █ █ ▓                                 │
│ 2 █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █     │
│ 1 █ █ █ █ █ █ █ █ █ █ █ █ █ █ █ █     │
└─────────────────────────────────────────┘
  1 2 3 4 5 6 7 8 9...16...17...           n
    ↑   ↑   ↑       ↑
  resize resize resize resize
```

**Most operations cost 1 (cheap), few cost O(n) (expensive).**

Average remains constant!