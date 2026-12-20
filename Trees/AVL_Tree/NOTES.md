# AVL Trees

Notes on AVL trees: why they exist, balance factors, rotations, and worked insertion and deletion examples.

## Table of Contents

1. [Why AVL Trees?](#1-why-avl-trees)
2. [Balance Factor](#2-balance-factor)
3. [Rotations](#3-rotations)
4. [Worked Example: Insertion](#4-worked-example-insertion)
5. [Worked Example: Deletion](#5-worked-example-deletion)
6. [Quick Summary](#6-quick-summary)

---

## 1. Why AVL Trees?

The problem with a plain **BST** is the **skewed tree**. The worst case is a BST that degenerates into a linked list:

```
Right skewed          Left skewed

10                          9
  \                        /
   20                     8
     \                   /
      30                7
        \              /
         40           6
```

- The height becomes **n**, so insertion, searching and deletion all take **O(n)**.
- The fix is to **balance the BST**. A balanced BST is called an **AVL tree**, which avoids skew issues.
- Balancing keeps the height from growing beyond **log n**, so operations stay **O(log n)**.

Relationship between the tree types (each is a stricter subset of the previous one):

```
AVL ⊂ BST ⊂ BT
```

| Type | Rule |
|------|------|
| **BT** (Binary Tree) | Each node has at most 2 children |
| **BST** (Binary Search Tree) | BT + left < node < right |
| **AVL** | BST + balanced (every BF ∈ {-1, 0, 1}) |

---

## 2. Balance Factor

```
BF = height(left subtree) − height(right subtree)
```

- A node is balanced if **BF ∈ {-1, 0, 1}**.
- If any node's BF is outside this range, the tree is **imbalanced**.
- A tree is an **AVL tree** only if **every** node has BF ∈ {-1, 0, 1}.

**Example**

```
          (root)  BF = 2 − 2 = 0
          /     \
     (L)  BF=1   (R)  BF=-1
      /               \
    (LL)  BF=0        (RR)  BF=0
```

- Left subtree root: BF = 1 − 0 = **1**
- Right subtree root: BF = 0 − 1 = **-1**
- Root: BF = 2 − 2 = **0**

All BFs are among {-1, 0, 1}, so this is an **AVL tree**.

---

## 3. Rotations

When an insertion or deletion makes a node's BF reach **±2**, we rotate to restore balance.

> **Crucial node:** the node whose balance factor causes the problem (BF = ±2). When walking up from the changed node, fix the **first** (lowest) such node. Once it is fixed, stop.

Below, `A` is the unbalanced node, `B` is its child on the heavy side, and `C` is the grandchild.

### Case 1: RR (Right-Right) → single **left** rotation

```
A  (BF = -2)                 B  (BF = 0)
 \                          / \
  B  (BF = -1)     ==>     A   C
   \
    C
```

The middle element (`B`) becomes the root.

### Case 2: LL (Left-Left) → single **right** rotation

```
      A  (BF = 2)                B  (BF = 0)
     /                          / \
    B  (BF = 1)      ==>       C   A
   /
  C
```

### Case 3: RL (Right-Left) → **1 right + 1 left** rotation

```
A  (BF = -2)
 \
  C  (BF = 1)
 /
B
```

1. **First, right rotation** on `C`. This straightens it into an RR shape.

   ```
   A  (BF = -2)
    \
     B  (BF = -1)
      \
       C
   ```

2. **Second, left rotation** on `A`.

   ```
        B  (BF = 0)
       / \
      A   C
   ```

### Case 4: LR (Left-Right) → **1 left + 1 right** rotation

```
      Z  (BF = 2)
     /
    X  (BF = -1)
     \
      Y
```

1. **First, left rotation** on `X`. This straightens it into an LL shape.

   ```
        Z  (BF = 2)
       /
      Y  (BF = 1)
     /
    X
   ```

2. **Second, right rotation** on `Z`.

   ```
        Y  (BF = 0)
       / \
      X   Z
   ```

### Rotation cheat sheet

| Insertion case | Rotation(s) required |
|----------------|----------------------|
| **RR** | 1 left |
| **LL** | 1 right |
| **RL** | 1 right **&** 1 left |
| **LR** | 1 left **&** 1 right |

---

## 4. Worked Example: Insertion

**Q: How many rotations are required during AVL tree construction?**

**Data:** `35, 50, 40, 25, 30, 60, 78, 20, 28`

### Step 1: Insert 35, 50, 40 (RL case)

```
35  (BF = -2)
  \
   50  (BF = 1)
  /
40
```

- Imbalance at `35`, with path **R** then **L**, so this is an **RL** case.
- **First right** rotation on `50`, then **second left** rotation on `35`.

```
    40
   /  \
  35   50
```

### Step 2: Insert 25 (no rotation)

```
      40  (BF = 1)
     /  \
   35    50
  (BF=1)
  /
25
```

AVL ✓

### Step 3: Insert 30 (LR case)

```
      40
     /  \
   35    50      ← 35 has BF = 2 (first problem, stop here)
   /
 25  (BF = -1)
   \
    30
```

- Imbalance at `35`, with path **L** then **R**, so this is an **LR** case.
- **First left** rotation on `25`, then **second right** rotation on `35`.

```
    30
   /  \
 25    35
```

Tree becomes:

```
      40  (BF = 1)
     /  \
   30    50
  /  \
25    35
```

### Step 4: Insert 60 (no rotation)

```
        40  (BF = 0)
       /  \
     30    50  (BF = -1)
    /  \     \
  25   35     60
```

AVL ✓

### Step 5: Insert 78 (RR case)

```
40
├── 30 ── (25, 35)
└── 50  (BF = -2)  ← problem
     \  R
      60  (BF = -1)
       \  R
        78
```

- Imbalance at `50`, with path **R** then **R**, so this is an **RR** case.
- A single **left** rotation fixes it.

```
50                 60
  \               /  \
   60     ==>    50   78
     \
      78
```

Tree becomes:

```
          40
        /    \
      30      60
     /  \    /  \
   25   35  50   78
```

### Step 6: Insert 20 and 28 (no rotations)

Both insertions leave every BF within {-1, 0, 1}.

```
              40
            /    \
          30      60
         /  \    /  \
       25   35  50   78
      /  \
    20    28
```

Final tree is AVL ✓

### Rotation count

| Insertion | Case | Rotations |
|-----------|------|-----------|
| 40 | RL | 1 right + 1 left |
| 30 | LR | 1 left + 1 right |
| 78 | RR | 1 left |

**Total rotations = 3 left, 2 right = 5 rotations**

---

## 5. Worked Example: Deletion

**Deletion works the same way as in a BST**, followed by checking the balance factors again on the way back up. Rotate if any node reaches ±2.

BST deletion cases:

| Case | Action |
|------|--------|
| No child (leaf) | Remove the node |
| 1 child | Replace the node by its child |
| 2 children | Replace with the **inorder predecessor** (as done in these notes) |

**Starting tree:**

```
                14
              /    \
            11      19
           /  \    /  \
          7   12  17   53
         / \    \  /   /  \
        4   8   13 16 20   60
```

### Step 1: Delete 8 (no child)

Remove the leaf, then re-check all balance factors. Everything is still within {-1, 0, 1}, so the tree is **AVL ✓** and no rotation is needed.

```
                14 (0)
              /    \
         11 (0)     19 (0)
         /   \      /   \
     7 (1)  12(-1) 17(1)  53 (0)
      /        \    /     /  \
     4          13 16   20    60
```

### Step 2: Delete 7 (1 child)

Replace the parent (`7`) by its child (`4`).

```
                14
              /    \
            11      19
           /  \    /  \
          4   12  17   53
                \  /   /  \
                13 16 20   60
```

AVL ✓

### Step 3: Delete 11 (2 children)

Replace `11` with its **inorder predecessor** (`4`).

```
                14
              /    \
            4(-2)   19         ← problem: BF = -2
              \    /  \
              12  17   53
                \  /   /  \
                13 16 20   60
```

- Imbalance at `4`, with path **R** then **R**, so this is an **RR** case.
- A single **left** rotation fixes it.

```
4                  12
  \               /  \
   12     ==>    4    13
     \
      13
```

Tree becomes:

```
                14 (-1)
              /    \
         12 (0)     19 (0)
         /   \      /   \
        4    13   17(1)  53 (0)
                   /     /  \
                  16    20   60
```

AVL ✓

### Step 4: Delete 14 (2 children)

Replace `14` with its **inorder predecessor** (`13`).

```
                13 (-1)
              /    \
         12 (1)     19 (0)
         /          /   \
        4        17(1)   53 (0)
                  /      /  \
                 16     20   60
```

AVL ✓

### Step 5: Delete 17 (1 child)

Replace `17` by its child (`16`).

```
                13 (-1)
              /    \
         12 (1)     19 (-1)
         /          /   \
        4          16    53 (0)
                         /  \
                        20   60
```

AVL ✓

---

## 6. Quick Summary

- **BF = height(left) − height(right)**. A valid AVL node has BF ∈ {-1, 0, 1}.
- A BST can degrade to a linked list, giving **O(n)** operations. An AVL tree keeps the height at **O(log n)**, so all operations are **O(log n)**.
- Find the **first (lowest) unbalanced node** and rotate there.

| Shape | Fix |
|-------|-----|
| RR | Left rotation |
| LL | Right rotation |
| RL | Right rotation, then left rotation |
| LR | Left rotation, then right rotation |

- The **middle element** of the three involved nodes becomes the new subtree root.
- **Deletion** is the same as in a BST (using the inorder predecessor for 2 children), followed by re-checking balance factors.
