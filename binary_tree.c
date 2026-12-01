#include <stdio.h>
#include <stdlib.h>
#include "binary_tree.h"

BST * bst_create(CmpFunc cmp_func) {
    BST *tree = (BST *)malloc(sizeof(BST));
    tree->root = NULL;
    tree->cmp_func = cmp_func;
    return tree;
}

void bst_clear(BST *tree) {
    BSTNode * stack[100];
    int top = 0;
    BSTNode *current = tree->root;
    stack[top] = current;
    while (current != NULL && top != -1) {
        if (current->left != NULL) {
            current = current->left;
            top++;
            stack[top] = current;
        }
        else {
            while(stack[top]->right == NULL && top != -1) {
                stack[top]->data = NULL;
                stack[top] = NULL;
                top--;
                }
            if (top != -1) {
                current = stack[top]->right;
                stack[top]->data = NULL;
                stack[top] = NULL;
                stack[top] = current;
            }
            else {
                break;
            }
        }
    }
}

void bst_destroy(BST *tree) {
    bst_clear(tree);
    free(tree);
}

size_t bst_size(BST *tree) {
    // Implementation for getting the size of the tree
    size_t size = 0;
    BSTNode * stack[100];
    int top = 0;
    BSTNode *current = tree->root;
    stack[top] = current;
    while (current != NULL && top != -1) {
        if (current->left != NULL) {
            current = current->left;
            top++;
            stack[top] = current;
        }
        else {
            while(stack[top]->right == NULL && top != -1) {
                if (stack[top]->data != NULL) {
                    size++;
                }
                stack[top] = NULL;
                top--;
            }
            if (top != -1) {
                if (stack[top]->data != NULL) {
                size++;
                }
                current = stack[top]->right;
                stack[top] = current;
            }
            else {
                break;
            }
            }
        }
    return size;
}

Pointer bst_find(BST *tree, Pointer data) {
    BSTNode *current = tree->root;
    while (current != NULL) {
        int cmp_result = tree->cmp_func(data, current->data);
        if (cmp_result == 0) {
            return current->data;
        } else if (cmp_result < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL; // Element not found
}

Pointer bst_insert(BST *tree, Pointer data) {
    BSTNode *new_node = (BSTNode *)malloc(sizeof(BSTNode));
    if (new_node == NULL) {
        return NULL; // Memory allocation failed
    }
    BSTNode *current = tree->root;
    while (current != NULL) {
        int cmp_result = tree->cmp_func(data, current->data);
        if (cmp_result == 0) {
            Pointer old_data = current->data;
            current->data = data;
            free(new_node);
            return old_data;
        } else if (cmp_result < 0) {
            if (current->left == NULL) {
                current->left = new_node;
                new_node->data = data;
                new_node->left = NULL;
                new_node->right = NULL;
                return NULL; // No data replaced
            }
            current = current->left;
        } else {
            if (current->right == NULL) {
                current->right = new_node;
                new_node->data = data;
                new_node->left = NULL;
                new_node->right = NULL;
                return NULL; // No data replaced
            }
            current = current->right;
        }
    }
    tree->root = new_node;
    new_node->data = data;
    new_node->left = NULL;
    new_node->right = NULL;
    return NULL; // No data replaced
}

Pointer bst_delete(BST *tree, Pointer data) {
    BSTNode *current = tree->root;
    BSTNode *parent = NULL;
    int parent_direction = 0; // 0: root, -1: left, 1: right
    if (data == NULL) {
        return NULL; // Invalid data
    }
    while (current != NULL)
    {   
        int cmp_result = tree->cmp_func(data, current->data);
        if (cmp_result == 0)
        {
            Pointer old_data = current->data;
            if (current->left == NULL && current->right == NULL)
            {
                if (parent == NULL)
                {
                    tree->root = NULL;
                }
                else if (parent_direction == -1)
                {
                    parent->left = NULL;
                }
                else
                {
                    parent->right = NULL;
                }
            }
            else if (current->left == NULL || current->right == NULL)
            {
                BSTNode *child = (current->left != NULL) ? current->left : current->right;
                if (parent == NULL)
                {
                    tree->root = child;
                }
                else if (parent_direction == -1)
                {
                    parent->left = child;
                }
                else
                {
                    parent->right = child;
                }
            }
            else
            {
                BSTNode *successor_parent = current;
                BSTNode *successor = current->right;
                while (successor->left != NULL)
                {
                    successor_parent = successor;
                    successor = successor->left;
                }
                current->data = successor->data;
                if (successor_parent->left == successor)
                {
                    successor_parent->left = successor->right;
                }
                else
                {
                    successor_parent->right = successor->right;
                }
            }
            return old_data;
        }
        else if (cmp_result < 0)
        {
            parent = current;
            current = current->left;
            parent_direction = -1;
        }
        else
        {
            parent = current;
            current = current->right;
            parent_direction = 1;
        }
    }
    return NULL; // Element not found
    // Implementation for deleting an element from the tree
}

void bst_foreach(BST *tree, void (*foreach_func)(Pointer data, Pointer extra_data), Pointer extra_data) {
    BSTNode *stack[100];
    int top = 0;
    BSTNode *current = tree->root;
    stack[top] = current;
    while (current != NULL && top != -1) {
        if (current->left != NULL) {
            current = current->left;
            top++;
            stack[top] = current;
        }
        else {
            while(stack[top]->right == NULL && top != -1) {
                foreach_func(stack[top]->data, extra_data);
                stack[top] = NULL;
                top--;
                current = stack[top];
                }
            foreach_func(stack[top]->data, extra_data);
            current = current->right;
            stack[top] = current;
            }
        }
}