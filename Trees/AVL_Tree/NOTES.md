# AVL Tree

An **AVL Tree** is a self-balancing **Binary Search Tree (BST)** where the heights of the two child subtrees of any node differ by at most **1**.

---

## Why AVL Trees? (The Skewed BST Problem)

In a standard **BST**, inserting keys in sorted (or reverse-sorted) order can produce a **skewed tree**, which degenerates into a linked list:

```text
Right-Skewed BST          Left-Skewed BST

       10                        9
         \                      /
          20                   8
            \                 /
             30              7
               \            /
                40         6