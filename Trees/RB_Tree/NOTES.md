# Red-Black Tree

**Notation used in diagrams:** `10B` = node with key 10, colored **B**lack. `7R` = node with key 7, colored **R**ed. Nil leaves are omitted from the diagrams (they are always black).

---

## 1. Why Red-Black Trees?

- In an **AVL tree** you sometimes have to do multiple rotations.
- In a **Red-Black tree**, at most **2 rotations** are required and the tree stays balanced.
- Sometimes only **recoloring** the nodes is needed, with no rotation at all.

| | AVL Tree | Red-Black Tree |
|---|---|---|
| Balance | Strictly height balanced | Roughly height balanced |
| Searching | Faster | Slower |
| Insertion & deletion | Slower | Faster |

---

## 2. Properties

1. It is a self-balancing BST.
2. Every node is either red or black.
3. The root is always black.
4. Every leaf (Nil) is black.
5. If a node is red, then its children are black (no two reds in a row).
6. Every path from a node to any of its descendant Nil nodes has the same number of black nodes.

### Example RB-tree

```
            10B
          /     \
       5R         15R
      /  \        /  \
   2B    7B     12B   20B
        /  \
      6R    8R
```

### Useful facts

- Every AVL tree can be colored as an RB-tree, but not every RB-tree is an AVL tree.
- Every **perfect tree with all black nodes** is an RB-tree.

```
           10B
         /     \
      5B         15B
     /  \       /   \
   2B    7B   11B   20B
```

### Not an RB-tree

```
          10B
         /   \
      4R      15B
     /  \
   2B    5R
```

This violates the rules: `4R` has a red child `5R` (property 5), and the black count differs between paths (property 6).

### Path length rule

In an RB-tree, the path from the root to the **farthest** leaf is **no longer than twice** the path from the root to the **nearest** leaf.

```
          10B
         /   \
      4R      15B
     /  \
   2B    5B
  /
1R
```

- Longest path = 4 (`10 → 4 → 2 → 1`)
- Shortest path = 2 (`10 → 15`)
- 4 = 2 × 2 ✓

---

## 3. Insertion

### Rules

1. If the tree is empty, create the new node as the **root** with color **black**.
2. If the tree is not empty, create the new node as a **leaf** with color **red**.
3. If the **parent** of the new node is **black**, exit.
4. If the **parent** of the new node is **red**, check the color of the parent's sibling (the **uncle**) of the new node:
   - **a)** If the uncle is **black or null** → do a suitable **rotation** and **recolor**.
   - **b)** If the uncle is **red** → **recolor**. Also check if the parent's parent (grandparent) of the new node is not the root; if it isn't, recolor it too and **recheck** from there.

### Worked example

**Insert:** `10, 18, 7, 15, 16, 30, 25, 40, 60, 2, 1, 70`

#### Insert 10 (Rule 1: root is black)

```
10B
```

#### Insert 18 (Rule 2: new node is red; Rule 3: parent is black, so exit)

```
10B
   \
    18R
```

#### Insert 7 (parent is black, exit)

```
     10B
    /   \
  7R     18R
```

#### Insert 15

New node is always red. `15R` has a red parent `18R`, which violates the RB rules.

```
     10B
    /   \
  7R     18R
        /
     15R
```

**Rule 4:** 15's parent = 18, and 18's sibling (7) is **red** → **Rule 4(b): recolor**.

- Recolor `7` and `18` to black.
- 18's parent is the root, so nothing further to recolor.

```
     10B
    /   \
  7B     18B
        /
     15R
```

#### Insert 16

```
     10B
    /   \
  7B     18B
        /
     15R
        \
         16R
```

16's uncle is **Nil** (black) → **Rule 4(a): rotations** (left-right case).

1. Left rotate at `15`.
2. Right rotate at `18`.

```
    18             18
   /              /
 15      →      16       →      16
   \           /               /  \
    16       15              15    18
```

Then recolor: `16` becomes black, and `15` and `18` become red. Tree becomes:

```
     10B
    /   \
  7B     16B
        /   \
     15R     18R
```

#### Insert 30

```
     10B
    /   \
  7B     16B
        /   \
     15R     18R
                \
                 30R
```

30's uncle (`15`) is **red** → **recolor**. 30's grandparent (`16`) is not the root, so recolor it too (it becomes red).

```
     10B
    /   \
  7B     16R
        /   \
     15B     18B
                \
                 30R
```

#### Insert 25

```
     10B
    /   \
  7B     16R
        /   \
     15B     18B
                \
                 30R
                /
             25R
```

25's uncle is **Nil** (black) → rotations (right-left case).

1. Right rotate at `30`.
2. Left rotate at `18`.

```
18          18             25
  \           \           /  \
   30   →     25    →   18    30
  /             \
25               30
```

Rotated and recolored (`25` black, `18` and `30` red):

```
     10B
    /   \
  7B     16R
        /   \
     15B     25B
            /   \
         18R     30R
```

#### Insert 40

40's uncle (`18`) is **red** → **recolor** (`18` and `30` black, `25` red).

```
     10B
    /   \
  7B     16R
        /   \
     15B     25R      ← conflict: 16R and 25R are red/red
            /   \
         18B     30B
                    \
                     40R
```

`16` and `25` are red/red, and `25`'s uncle (`7`) is **black** → **left rotation** at `10`, then recolor (`16` black, `10` red).

```
           16B
         /     \
      10R       25R
     /   \     /   \
   7B   15B  18B   30B
                      \
                       40R
```

#### Insert 60

```
           16B
         /     \
      10R       25R
     /   \     /   \
   7B   15B  18B   30B
                      \
                       40R
                          \
                           60R
```

60's uncle is **Nil** (black) → **left rotation** at `30`, then recolor (`40` black, `30` and `60` red).

```
30             40
  \           /  \
   40    →  30    60
     \
      60
```

Tree becomes:

```
           16B
         /     \
      10R       25R
     /   \     /   \
   7B   15B  18B   40B
                  /   \
               30R     60R
```

#### Insert 2

Parent `7` is black → exit.

```
           16B
         /     \
      10R       25R
     /   \     /   \
   7B   15B  18B   40B
  /                /   \
2R              30R     60R
```

#### Insert 1

`1` is the left child of `2R`. 1's uncle (the right child of `7`) is **Nil** (black) → **right rotation** at `7`, then recolor (`2` black, `1` and `7` red).

```
    7              2
   /              / \
  2      →      1     7
 /
1
```

Tree becomes:

```
              16B
            /     \
        10R         25R
       /    \      /    \
    2B      15B  18B     40B
   /  \                 /   \
 1R    7R            30R     60R
```

#### Insert 70

```
              16B
            /     \
        10R         25R
       /    \      /    \
    2B      15B  18B     40B
   /  \                 /   \
 1R    7R            30R     60R
                                \
                                 70R
```

70's uncle (`30`) is **red** → **recolor** (`30` and `60` black, `40` red).

Then `40` and `25` are red/red. 40's uncle (`10`) is **red** → **recolor** (`10` and `25` black). The grandparent `16` is the root, so it stays black.

**Final tree:**

```
              16B
            /     \
        10B         25B
       /    \      /    \
    2B      15B  18B     40R
   /  \                 /   \
 1R    7R            30B     60B
                                \
                                 70R
```

---

## 4. Deletion

- If deleting a **red node**, there is nothing to change, so simply delete it.
- Deletion is similar to a BST deletion.
- If the deleted node is **black**, the "same number of black nodes in all paths" property could be violated, so we have to fix it.

### Steps

1. Perform standard **BST deletion**.
2. Fix any violation using the cases below.

### Case I: the node is red → simply delete it

**Delete 30:**

```
     10B                     10B
    /   \                   /   \
  7B     20B      →       7B     20B
            \
             30R
```

### BST deletion where a black node is replaced

**Delete 20:**

```
     10B                         10B
    /   \                       /   \
  7B     20B         →        7B     30B
            \
             30R
```

`20` was replaced by `30`, and `30` takes the color black.

### Replacing with the inorder successor

**Delete 30 from this tree:**

```
           10B
         /     \
      5R         30R
     /  \       /   \
   2B    9B   25B    40B
                     /
                  38R
```

The inorder successor of `30` is `38` (a red leaf). Put it in 30's place and delete the red leaf; nothing else to fix.

```
           10B
         /     \
      5R         38R
     /  \       /   \
   2B    9B   25B    40B
```

### Another tree

**Delete 30:**

```
           10B
         /     \
      5B         30B
     /  \       /   \
   2B    9B   25B    40R
                     /   \
                  35B     50B
                     \
                      38R
```

- The inorder successor of `30` is `35`.
- `35` also has one child (`38`), so we replace it with its child.

```
           10B
         /     \
      5B         35B
     /  \       /   \
   2B    9B   25B    40R
                     /   \
                  38B     50B
```

### Case II: root is Double Black (DB)

If the root is Double Black, **just remove the DB**.

### Case III: DB's sibling is black, and both of its children are black

Remove the DB:

1. **Add black to its parent.**
   - If the parent is **red**, it becomes **black**.
   - If the parent is **black**, it becomes **DB**.
2. **Make the sibling red.**

### When does a DB appear?

**Delete 20** from this tree:

```
        10B
       /   \
     5B     20R
           /   \
        15B     30B
```

The inorder successor of `20` is `30`, but `30` is **black**. `30` replaces `20` (taking its red color), and the spot where `30` was becomes a **Nil Double Black**:

```
        10B
       /   \
     5B     30R
           /   \
        15B     Nil (DB)
```

**If a DB exists, apply the other cases.**

### Case III example

**Delete 15:**

```
        10B                          10B
       /   \                        /   \
     5B     20R         →         5B     20B
           /   \                             \
        15B     30B                           30R
```

`15` is black and its sibling `30` is also black (with black Nil children). So the parent `20` (red) takes the extra black and becomes **black**, and the sibling `30` becomes **red**.

### Case III cascading up (DB moves to the parent)

**Delete 15:**

```
          10B
        /     \
      5B       20B
     /  \     /   \
   1B    7B  15B   30B
```

`15` gets deleted and that node becomes DB. Its sibling `30` and the sibling's children are black, so the parent becomes DB:

- `20` becomes **DB**.
- `30` (the sibling) becomes **red**.

```
          10B
        /     \
      5B       20 (DB)
     /  \          \
   1B    7B         30R
```

Now `20` again gives its DB to `10`, and `5` becomes red:

```
          10 (DB)
        /     \
      5R       20B
     /  \         \
   1B    7B        30R
```

The root is DB, so we just **remove the DB** (Case II).

**Tree becomes:**

```
          10B
        /     \
      5R       20B
     /  \         \
   1B    7B        30R
```

### Case IV: DB's sibling is red

1. Swap the colors of the parent and its sibling.
2. Rotate the parent in the direction of the DB.
3. Reapply the cases.

**Delete 15:**

```
          10B
        /     \
      5B       20B
     /  \     /   \
   1B    7B  15B   30R
                  /   \
               25B     40B
```

`15` gets deleted and the node becomes DB. **DB's sibling (`30`) is red.**

**Recolor** (swap colors of parent `20` and sibling `30`):

```
          10B
        /     \
      5B       20R
     /  \     /   \
   1B    7B  Nil    30B
                (DB) /  \
                  25B    40B
```

**After rotation** (rotate `20` in DB's direction, i.e. left):

```
          10B
        /     \
      5B       30B
     /  \     /   \
   1B    7B  20R   40B
            /   \
        Nil     25B
        (DB)
```

Now DB's sibling (`25`) is black → **Case III**: DB's parent (`20`) becomes black and the sibling (`25`) becomes red.

**Tree becomes:**

```
          10B
        /     \
      5B       30B
     /  \     /   \
   1B    7B  20B   40B
                \
                 25R
```

### Case V: DB's sibling is black, the sibling's far child is black, but the near child is red

"Far" and "near" are relative to the DB.

**Steps:**

1. Swap the color of DB's sibling and the sibling's child that is **near** to the DB.
2. Rotate DB's sibling in the **opposite direction** to the DB.

**Example:**

```
          10B
        /     \
      5B       30B
     /  \     /   \
   1B    7B  25R   40B
            /   \
         20B     28B
```

**Delete 1.** In the notes' drawing, the DB ends up at `5` (with `7` red):

```
          10B
        /     \
     5 (DB)    30B
        \     /   \
        7R  25R    40B
           /   \
        20B     28B
```

DB's sibling `30` is black, its near child (`25`) is red, and its far child (`40`) is black → **Case V**.

`30` becomes **red** and its near child `25` becomes **black**:

```
          10B
        /     \
     5 (DB)    30R
        \     /   \
        7R  25B    40B
           /   \
        20B     28B
```

Now rotate `30` in the opposite direction of the DB (right rotation).

### Case VI: DB's sibling is black and its far child is red

**Steps:**

1. Swap the colors of the parent and the sibling.
2. Rotate the parent in the DB's direction.
3. Remove the DB.
4. Change the color of the red (far) child to black.

After Case V's rotation, `30` is red because of the DB, so it rotates in its opposite direction. The tree is:

```
          10B
        /     \
     5 (DB)    25B
        \     /   \
        7R  20B    30R
                  /   \
               28B     40B
```

DB's parent (`10`) and sibling (`25`) are both black, so swapping their colors changes nothing. `10` rotates in the DB's direction (left).

**After rotation:**

```
              25B
            /     \
        10B         30R
       /   \       /   \
  5 (DB)   20B   28B    40B
     \
     7R
```

Now `30` (the red far child) becomes **black** and we remove the DB.

**Final tree:**

```
              25B
            /     \
        10B         30B
       /   \       /   \
     5B    20B   28B    40B
       \
        7R
```

---

## 5. Deletion Cases: Summary

| Case | Situation | Action |
|---|---|---|
| **I** | Deleted node is red | Simply delete it |
| **II** | Root is DB | Just remove the DB |
| **III** | DB's sibling is black and both its children are black | Add black to the parent (red → black, black → DB) and make the sibling red |
| **IV** | DB's sibling is red | Swap colors of parent and sibling, rotate the parent toward the DB, then reapply the cases |
| **V** | Sibling is black, far child is black, near child is red | Swap colors of sibling and its near child, rotate the sibling away from the DB, then go to Case VI |
| **VI** | Sibling is black, far child is red | Swap colors of parent and sibling, rotate the parent toward the DB, remove the DB, make the red far child black |
