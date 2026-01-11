# Memory Layout of Dynamic Arrays

## Physical Memory Organization

```
Heap Memory:
┌─────────────────────────────────────┐
│   Stack (local variables)           │
├─────────────────────────────────────┤
│                                     │
│   Free Space                        │
│                                     │
├─────────────────────────────────────┤
│  [1][2][3][4][_][_][_][_]          │ ← Dynamic array
│   size=4, capacity=8                │
├─────────────────────────────────────┤
│   Other heap allocations            │
└─────────────────────────────────────┘
```

## Array Structure in Memory

### Before Resize
```c
DynamicArray arr;
arr.data = malloc(4 * sizeof(int));  // Points to heap
arr.size = 2;
arr.capacity = 4;

Memory:
┌────────┬────────┬────────┬────────┐
│   10   │   20   │  ???   │  ???   │
└────────┴────────┴────────┴────────┘
  arr[0]    arr[1]   unused   unused
```

### During Resize (2x growth)
```c
// Step 1: Allocate new block
void* new_data = malloc(8 * sizeof(int));

Memory After Allocation:
Old block:  ┌────────┬────────┬────────┬────────┐
            │   10   │   20   │  ???   │  ???   │
            └────────┴────────┴────────┴────────┘

New block:  ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┐
            │  ???   │  ???   │  ???   │  ???   │  ???   │  ???   │  ???   │  ???   │
            └────────┴────────┴────────┴────────┴────────┴────────┴────────┴────────┘

// Step 2: Copy elements
memcpy(new_data, arr.data, arr.size * sizeof(int));

New block after copy:
            ┌────────┬────────┬────────┬────────┬────────┬────────┬────────┬────────┐
            │   10   │   20   │  ???   │  ???   │  ???   │  ???   │  ???   │  ???   │
            └────────┴────────┴────────┴────────┴────────┴────────┴────────┴────────┘

// Step 3: Free old and update pointer
free(arr.data);
arr.data = new_data;
arr.capacity = 8;
```

## Pointer Indirection

The dynamic array uses **pointer indirection**:

```c
Stack:                          Heap:
┌──────────────┐               
│ DynamicArray │               
├──────────────┤               
│ data ●──────────────→ ┌─────────────┐
│ size │ 2   │               │   10      │
│ capacity │ 8 │               │   20      │
└──────────────┘               │  (empty)  │
                               │           │
                               └─────────────┘
```

## Cache Implications

### Good: Contiguous Layout
```
CPU Cache Line (64 bytes)
┌──────────────────────────────────────┐
│ [int][int][int][int][int][int]...    │ ← Sequential access is fast
└──────────────────────────────────────┘
 All elements in one cache line!
```

### Bad: During Resize
```
Old location:   [1][2][3][4]________
New location (far away in heap):
                ________________[1][2][3][4][5][6][7][8]
                
Cache miss! Need to fetch from main memory.
```

### Good: After Resize
```
New location has all elements contiguous:
┌──────────────────────────────────────┐
│ [1][2][3][4][5][6][7][8]             │ ← Excellent locality
└──────────────────────────────────────┘
```

## Memory Usage Example

For n elements with 2x growth strategy:

| n | Capacity | Wasted Space | Efficiency |
|---|----------|--------------|-----------|
| 1 | 1 | 0% | 100% |
| 2 | 2 | 0% | 100% |
| 3 | 4 | 25% | 75% |
| 4 | 4 | 0% | 100% |
| 5 | 8 | 37.5% | 62.5% |
| 8 | 8 | 0% | 100% |
| 9 | 16 | 43.75% | 56.25% |
| 16 | 16 | 0% | 100% |

**Pattern**: Worst case ~50% wasted (right after resize to 2x).

## Alignment and Padding

Modern allocators align memory blocks:

```c
int* arr = malloc(7 * sizeof(int));
// Actual allocation: 32 bytes (aligned to 8-byte boundary)
// 7 ints × 4 bytes = 28 bytes + 4 bytes padding
```

This helps with:
- SIMD operations
- Cache line alignment
- Memory access performance