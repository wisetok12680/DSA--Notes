#include <stdio.h>
#include <stdlib.h>

// Red-Black Tree Color enumeration
typedef enum { RED, BLACK } Color;

// Red-Black Tree Node structure
typedef struct Node {
  int data;
  Color color;
  struct Node *left;
  struct Node *right;
  struct Node *parent;
} Node;

// Red-Black Tree Structure holding root and sentinel NIL node
typedef struct RedBlackTree {
  Node *root;
  Node *NIL;
} RedBlackTree;

// Function Prototypes
RedBlackTree *createTree();
Node *createNode(RedBlackTree *tree, int data);
void rotateLeft(RedBlackTree *tree, Node *x);
void rotateRight(RedBlackTree *tree, Node *y);
void rbInsert(RedBlackTree *tree, int data);
void rbInsertFixup(RedBlackTree *tree, Node *z);
Node *treeMinimum(RedBlackTree *tree, Node *x);
void rbTransplant(RedBlackTree *tree, Node *u, Node *v);
void rbDelete(RedBlackTree *tree, Node *z);
void rbDeleteFixup(RedBlackTree *tree, Node *x);
Node *searchNode(RedBlackTree *tree, Node *node, int data);
void inorderTraversal(RedBlackTree *tree, Node *node);
void printTreeStructure(RedBlackTree *tree, Node *root, int space);
void destroyTree(RedBlackTree *tree, Node *node);
void freeTree(RedBlackTree *tree);

// Initialize Red-Black Tree with Sentinel NIL node
RedBlackTree *createTree() {
  RedBlackTree *tree = (RedBlackTree *)malloc(sizeof(RedBlackTree));
  if (!tree) {
    perror("Failed to allocate memory for tree");
    exit(EXIT_FAILURE);
  }

  // Sentinel NIL node setup
  tree->NIL = (Node *)malloc(sizeof(Node));
  tree->NIL->color = BLACK;
  tree->NIL->data = 0;
  tree->NIL->left = tree->NIL;
  tree->NIL->right = tree->NIL;
  tree->NIL->parent = tree->NIL;

  tree->root = tree->NIL;
  return tree;
}

// Helper to create a new RED node
Node *createNode(RedBlackTree *tree, int data) {
  Node *newNode = (Node *)malloc(sizeof(Node));
  if (!newNode) {
    perror("Failed to allocate memory for node");
    exit(EXIT_FAILURE);
  }
  newNode->data = data;
  newNode->color = RED; // New nodes are always inserted as RED
  newNode->left = tree->NIL;
  newNode->right = tree->NIL;
  newNode->parent = tree->NIL;
  return newNode;
}

// Left Rotation
void rotateLeft(RedBlackTree *tree, Node *x) {
  Node *y = x->right;
  x->right = y->left;

  if (y->left != tree->NIL) {
    y->left->parent = x;
  }

  y->parent = x->parent;

  if (x->parent == tree->NIL) {
    tree->root = y;
  } else if (x == x->parent->left) {
    x->parent->left = y;
  } else {
    x->parent->right = y;
  }

  y->left = x;
  x->parent = y;
}

// Right Rotation
void rotateRight(RedBlackTree *tree, Node *y) {
  Node *x = y->left;
  y->left = x->right;

  if (x->right != tree->NIL) {
    x->right->parent = y;
  }

  x->parent = y->parent;

  if (y->parent == tree->NIL) {
    tree->root = x;
  } else if (y == y->parent->right) {
    y->parent->right = x;
  } else {
    y->parent->left = x;
  }

  x->right = y;
  y->parent = x;
}

// Insert Fixup to preserve RBT properties after insertion
void rbInsertFixup(RedBlackTree *tree, Node *z) {
  while (z->parent->color == RED) {
    if (z->parent == z->parent->parent->left) {
      Node *y = z->parent->parent->right; // Uncle
      if (y->color == RED) {
        // Case 1: Uncle is RED
        z->parent->color = BLACK;
        y->color = BLACK;
        z->parent->parent->color = RED;
        z = z->parent->parent;
      } else {
        if (z == z->parent->right) {
          // Case 2: Uncle is BLACK, z is right child
          z = z->parent;
          rotateLeft(tree, z);
        }
        // Case 3: Uncle is BLACK, z is left child
        z->parent->color = BLACK;
        z->parent->parent->color = RED;
        rotateRight(tree, z->parent->parent);
      }
    } else {
      // Symmetrical case (z->parent is right child of its parent)
      Node *y = z->parent->parent->left; // Uncle
      if (y->color == RED) {
        // Case 1: Uncle is RED
        z->parent->color = BLACK;
        y->color = BLACK;
        z->parent->parent->color = RED;
        z = z->parent->parent;
      } else {
        if (z == z->parent->left) {
          // Case 2: Uncle is BLACK, z is left child
          z = z->parent;
          rotateRight(tree, z);
        }
        // Case 3: Uncle is BLACK, z is right child
        z->parent->color = BLACK;
        z->parent->parent->color = RED;
        rotateLeft(tree, z->parent->parent);
      }
    }
  }
  tree->root->color = BLACK;
}

// Insert key into Red-Black Tree
void rbInsert(RedBlackTree *tree, int data) {
  Node *z = createNode(tree, data);
  Node *y = tree->NIL;
  Node *x = tree->root;

  while (x != tree->NIL) {
    y = x;
    if (z->data < x->data) {
      x = x->left;
    } else if (z->data > x->data) {
      x = x->right;
    } else {
      // Duplicate keys not allowed in this simple implementation
      printf("Key %d already exists in the tree. Skipping insertion.\n", data);
      free(z);
      return;
    }
  }

  z->parent = y;
  if (y == tree->NIL) {
    tree->root = z;
  } else if (z->data < y->data) {
    y->left = z;
  } else {
    y->right = z;
  }

  rbInsertFixup(tree, z);
}

// Find minimum node in a subtree
Node *treeMinimum(RedBlackTree *tree, Node *x) {
  while (x->left != tree->NIL) {
    x = x->left;
  }
  return x;
}

// Replace subtree rooted at u with subtree rooted at v
void rbTransplant(RedBlackTree *tree, Node *u, Node *v) {
  if (u->parent == tree->NIL) {
    tree->root = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }
  v->parent = u->parent;
}

// Delete Fixup to preserve RBT properties after deletion
void rbDeleteFixup(RedBlackTree *tree, Node *x) {
  while (x != tree->root && x->color == BLACK) {
    if (x == x->parent->left) {
      Node *w = x->parent->right; // Sibling

      // Case 1: Sibling w is RED
      if (w->color == RED) {
        w->color = BLACK;
        x->parent->color = RED;
        rotateLeft(tree, x->parent);
        w = x->parent->right;
      }

      // Case 2: Sibling w is BLACK and both of w's children are BLACK
      if (w->left->color == BLACK && w->right->color == BLACK) {
        w->color = RED;
        x = x->parent;
      } else {
        // Case 3: Sibling w is BLACK, w's left child is RED, right child is
        // BLACK
        if (w->right->color == BLACK) {
          w->left->color = BLACK;
          w->color = RED;
          rotateRight(tree, w);
          w = x->parent->right;
        }

        // Case 4: Sibling w is BLACK and w's right child is RED
        w->color = x->parent->color;
        x->parent->color = BLACK;
        w->right->color = BLACK;
        rotateLeft(tree, x->parent);
        x = tree->root;
      }
    } else {
      // Symmetrical Case: x is a right child
      Node *w = x->parent->left; // Sibling

      // Case 1: Sibling w is RED
      if (w->color == RED) {
        w->color = BLACK;
        x->parent->color = RED;
        rotateRight(tree, x->parent);
        w = x->parent->left;
      }

      // Case 2: Sibling w is BLACK and both of w's children are BLACK
      if (w->right->color == BLACK && w->left->color == BLACK) {
        w->color = RED;
        x = x->parent;
      } else {
        // Case 3: Sibling w is BLACK, w's right child is RED, left child is
        // BLACK
        if (w->left->color == BLACK) {
          w->right->color = BLACK;
          w->color = RED;
          rotateLeft(tree, w);
          w = x->parent->left;
        }

        // Case 4: Sibling w is BLACK and w's left child is RED
        w->color = x->parent->color;
        x->parent->color = BLACK;
        w->left->color = BLACK;
        rotateRight(tree, x->parent);
        x = tree->root;
      }
    }
  }
  x->color = BLACK;
}

// Delete node z from Red-Black Tree
void rbDelete(RedBlackTree *tree, Node *z) {
  if (z == NULL || z == tree->NIL) {
    printf("Node to delete not found.\n");
    return;
  }

  Node *y = z;
  Node *x;
  Color yOriginalColor = y->color;

  if (z->left == tree->NIL) {
    x = z->right;
    rbTransplant(tree, z, z->right);
  } else if (z->right == tree->NIL) {
    x = z->left;
    rbTransplant(tree, z, z->left);
  } else {
    // Node z has two non-NIL children
    y = treeMinimum(tree, z->right);
    yOriginalColor = y->color;
    x = y->right;

    if (y->parent == z) {
      x->parent = y;
    } else {
      rbTransplant(tree, y, y->right);
      y->right = z->right;
      y->right->parent = y;
    }

    rbTransplant(tree, z, y);
    y->left = z->left;
    y->left->parent = y;
    y->color = z->color;
  }

  free(z); // Free the unlinked node memory

  // If removed node's color was BLACK, property violations might occur
  if (yOriginalColor == BLACK) {
    rbDeleteFixup(tree, x);
  }
}

// Search for a node with target key
Node *searchNode(RedBlackTree *tree, Node *node, int data) {
  if (node == tree->NIL || data == node->data) {
    return node;
  }
  if (data < node->data) {
    return searchNode(tree, node->left, data);
  }
  return searchNode(tree, node->right, data);
}

// In-order Traversal (Sorted order)
void inorderTraversal(RedBlackTree *tree, Node *node) {
  if (node != tree->NIL) {
    inorderTraversal(tree, node->left);
    printf("%d(%s) ", node->data, node->color == RED ? "R" : "B");
    inorderTraversal(tree, node->right);
  }
}

// Pretty print tree layout vertically (Rotated 90 degrees)
void printTreeStructure(RedBlackTree *tree, Node *root, int space) {
  const int COUNT = 6;
  if (root == tree->NIL)
    return;

  space += COUNT;

  printTreeStructure(tree, root->right, space);

  printf("\n");
  for (int i = COUNT; i < space; i++)
    printf(" ");
  printf("%d[%s]\n", root->data, root->color == RED ? "R" : "B");

  printTreeStructure(tree, root->left, space);
}

// Recursive helper to free nodes
void destroyTree(RedBlackTree *tree, Node *node) {
  if (node != tree->NIL) {
    destroyTree(tree, node->left);
    destroyTree(tree, node->right);
    free(node);
  }
}

// Free complete tree including sentinel NIL
void freeTree(RedBlackTree *tree) {
  if (!tree)
    return;
  destroyTree(tree, tree->root);
  free(tree->NIL);
  free(tree);
}

// Main Driver Program
int main() {
  RedBlackTree *tree = createTree();

  printf("========================================\n");
  printf("   RED-BLACK TREE DELETION DEMO IN C    \n");
  printf("========================================\n\n");

  int keys[] = {20, 15, 25, 10, 18, 22, 30, 5, 12};
  int n = sizeof(keys) / sizeof(keys[0]);

  printf("1. Inserting keys: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", keys[i]);
    rbInsert(tree, keys[i]);
  }
  printf("\n\n");

  printf("In-order Traversal: ");
  inorderTraversal(tree, tree->root);
  printf("\n\nTree Structure (Rotated 90 degrees):\n");
  printTreeStructure(tree, tree->root, 0);
  printf("\n----------------------------------------\n");

  // Deletion Cases Demo
  int deleteKeys[] = {
      15, 25, 20}; // Tests multi-child, single/leaf child, and root deletion
  int numDeletes = sizeof(deleteKeys) / sizeof(deleteKeys[0]);

  for (int i = 0; i < numDeletes; i++) {
    int keyToDelete = deleteKeys[i];
    printf("\n2.%d Deleting Key: %d\n", i + 1, keyToDelete);

    Node *targetNode = searchNode(tree, tree->root, keyToDelete);
    if (targetNode != tree->NIL) {
      rbDelete(tree, targetNode);
      printf("Deletion successful!\n\n");
      printf("In-order Traversal: ");
      inorderTraversal(tree, tree->root);
      printf("\n\nTree Structure after deleting %d:\n", keyToDelete);
      printTreeStructure(tree, tree->root, 0);
      printf("\n----------------------------------------\n");
    } else {
      printf("Key %d not found in the tree.\n", keyToDelete);
    }
  }

  // Clean up memory
  printf("\nCleaning up memory...\n");
  freeTree(tree);
  printf("Red-Black Tree memory freed successfully.\n");

  return 0;
}
