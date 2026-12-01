#include <stdio.h>
#include <assert.h>
#include "binary_tree.c"

int _cmp_abs(Pointer data1, Pointer data2) {
    return abs(*(int*)data1)- abs(*(int*)data2);
}

int main() {
    int v10 = 10, v4 = 4, vm10 = -10, v12 = 12, v15 = 15, v13 = 13;
    int v5 = 5, vm15 = -15;
    int v_none = 0;

    BST* h = bst_create(_cmp_abs);
    assert(bst_insert(h, &v10) == NULL);
    assert(bst_insert(h, &v4)  == NULL);
    assert(bst_insert(h, &vm10) == &v10); // -10 заменил 10
    assert(bst_insert(h, &v12) == NULL);
    assert(bst_insert(h, &v15) == NULL);
    assert(bst_insert(h, &v13) == NULL);

    BST* n = bst_create(_cmp_abs);
    assert(bst_insert(n, &v_none) == NULL);

    BST* o = bst_create(_cmp_abs);

    assert(bst_find(h, &v5)  == NULL);
    assert(bst_find(h, &v4)  == &v4);
    assert(bst_find(h, &v10) == &vm10);
    assert(bst_find(h, &vm15) == &v15);

    assert(bst_size(h) == 5);
    assert(bst_size(n) == 1);
    assert(bst_size(o) == 0);

    assert(bst_delete(h, &vm15) == &v15);
    assert(bst_delete(h, &vm15) == NULL);
    assert(bst_size(h) == 4);

    bst_destroy(h);
    bst_destroy(n);
    bst_destroy(o);
}