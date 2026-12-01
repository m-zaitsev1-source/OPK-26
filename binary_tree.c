#include <stdio.h>
#include "binary_tree.h"

BST * bst_create(CmpFunc cmp_func) {
    BST *tree = (BST *)malloc(sizeof(BST));
    tree->root = NULL;
    tree->cmp_func = cmp_func;
    return tree;
}

void bst_clear(BST *tree) {
    // Implementation for clearing the tree nodes but not destroying the tree struct itself
}

void bst_destroy(BST *tree) {
    bst_clear(tree);
    free(tree);
}

size_t bst_size(BST *tree) {
    // Implementation for getting the size of the tree
}

Pointer bst_find(BST *tree, Pointer data) {
    // Implementation for finding an element in the tree
}

Pointer bst_insert(BST *tree, Pointer data) {
    // Implementation for inserting an element into the tree
}

Pointer bst_delete(BST *tree, Pointer data) {
    // Implementation for deleting an element from the tree
}

void bst_foreach(BST *tree, void (*foreach_func)(Pointer data, Pointer extra_data), Pointer extra_data) {
    // Implementation for traversing the tree and calling the function for each node
}