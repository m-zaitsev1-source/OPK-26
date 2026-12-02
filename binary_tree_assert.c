#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "binary_tree.c"
#define EPSILON 1e-9
#define BIG_NUM 100
void plus(Pointer a, Pointer b) {
    *(int *)a = *(int *)a + *(int *)b;
}

int _cmp_abs(Pointer data1, Pointer data2) {
    int abs1 = abs(*(int*)data1);
    int abs2 = abs(*(int*)data2);
    return abs1 - abs2;
}

int _cmp_abs_char(Pointer a, Pointer b) {
    int x = abs(*(const char *)a);
    int y = abs(*(const char *)b);
    return (x > y) - (x < y);
}

int _cmp_abs_double(Pointer a, Pointer b) {
    double x = fabs(*(const double *)a);
    double y = fabs(*(const double *)b);
    return fabs(x - y) < EPSILON ? 0 : (x > y) - (x < y);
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
    h = NULL;
    n = NULL;
    o = NULL;
    int *arr[BIG_NUM];
    BST* rand_tree = bst_create(_cmp_abs);
    for (int i = 0; i < BIG_NUM; i++) {
        arr[i] = (int*)malloc(sizeof(int));
        *arr[i] = rand() % 100;
        Pointer result = bst_insert(rand_tree, arr[i]);
    }
    size_t size = bst_size(rand_tree);
    assert(size <= BIG_NUM);
    for (int i = 0; i < BIG_NUM; i++) {
        *arr[i] = *arr[i]+ 1;
    }
    int a=1;
    bst_foreach(rand_tree, plus, &a);
    for (int i = 0; i < BIG_NUM; i++) {
        int* result = bst_find(rand_tree, arr[i]);
        if (result != NULL) {
            assert(*result == *arr[i]);
        }
    }
    for (int i = 0; i < BIG_NUM; i++) {
        Pointer result = bst_delete(rand_tree, arr[i]);
    }
    size = bst_size(rand_tree);
    assert(size == 0);
    bst_destroy(rand_tree);
    for (int i = 0; i < BIG_NUM; i++) {
        free(arr[i]);
    }

    // double
    double v10_d = 10.5, v4_d = 4.25, vm10_d = -10.5, v12_d = 12.0, v15_d = 15.75, v13_d = 13.1;
    double v5_d = 5.0, vm15_d = -15.75;
    double v_none_d = 0.0;

    BST* h_d = bst_create(_cmp_abs_double);
    assert(bst_insert(h_d, &v10_d)  == NULL);
    assert(bst_insert(h_d, &v4_d)   == NULL);
    assert(bst_insert(h_d, &vm10_d) == &v10_d);   // -10.5 заменил 10.5
    assert(bst_insert(h_d, &v12_d)  == NULL);
    assert(bst_insert(h_d, &v15_d)  == NULL);
    assert(bst_insert(h_d, &v13_d)  == NULL);

    BST* n_d = bst_create(_cmp_abs_double);
    assert(bst_insert(n_d, &v_none_d) == NULL);

    BST* o_d = bst_create(_cmp_abs_double);

    assert(bst_find(h_d, &v5_d)   == NULL);
    assert(bst_find(h_d, &v4_d)   == &v4_d);
    assert(bst_find(h_d, &v10_d)  == &vm10_d);
    assert(bst_find(h_d, &vm15_d) == &v15_d);

    assert(bst_size(h_d) == 5);
    assert(bst_size(n_d) == 1);
    assert(bst_size(o_d) == 0);

    assert(bst_delete(h_d, &vm15_d) == &v15_d);
    assert(bst_delete(h_d, &vm15_d) == NULL);
    assert(bst_size(h_d) == 4);

    bst_destroy(h_d);
    bst_destroy(n_d);
    bst_destroy(o_d);
    h_d = NULL;
    n_d = NULL;
    o_d = NULL;
    double *arr_d[BIG_NUM];
    BST* rand_tree_d = bst_create(_cmp_abs_double);
    for (int i = 0; i < BIG_NUM; i++) {
        arr_d[i] = (double*)malloc(sizeof(double));
        assert(arr_d[i] != NULL);
        *arr_d[i] = (rand() % 2001 - 1000) / 10.0;   // от -100.0 до 100.0 с шагом 0.1
        Pointer result = bst_insert(rand_tree_d, arr_d[i]);
    }
    size_t size_d = bst_size(rand_tree_d);
    assert(size_d <= BIG_NUM);
    for (int i = 0; i < BIG_NUM; i++) {
        Pointer result = bst_delete(rand_tree_d, arr_d[i]);
    }
    size_d = bst_size(rand_tree_d);
    assert(size_d == 0);
    bst_destroy(rand_tree_d);
    for (int i = 0; i < BIG_NUM; i++) {
        free(arr_d[i]);
    }
    // char
    char v10_c = 10, v4_c = 4, vm10_c = -10, v12_c = 12, v15_c = 15, v13_c = 13;
    char v5_c = 5, vm15_c = -15;
    char v_none_c = 0;

    BST* h_c = bst_create(_cmp_abs_char);
    assert(bst_insert(h_c, &v10_c)  == NULL);
    assert(bst_insert(h_c, &v4_c)   == NULL);
    assert(bst_insert(h_c, &vm10_c) == &v10_c);   // -10 заменил 10
    assert(bst_insert(h_c, &v12_c)  == NULL);
    assert(bst_insert(h_c, &v15_c)  == NULL);
    assert(bst_insert(h_c, &v13_c)  == NULL);

    BST* n_c = bst_create(_cmp_abs_char);
    assert(bst_insert(n_c, &v_none_c) == NULL);

    BST* o_c = bst_create(_cmp_abs_char);

    assert(bst_find(h_c, &v5_c)   == NULL);
    assert(bst_find(h_c, &v4_c)   == &v4_c);
    assert(bst_find(h_c, &v10_c)  == &vm10_c);
    assert(bst_find(h_c, &vm15_c) == &v15_c);

    assert(bst_size(h_c) == 5);
    assert(bst_size(n_c) == 1);
    assert(bst_size(o_c) == 0);

    assert(bst_delete(h_c, &vm15_c) == &v15_c);
    assert(bst_delete(h_c, &vm15_c) == NULL);
    assert(bst_size(h_c) == 4);

    bst_destroy(h_c);
    bst_destroy(n_c);
    bst_destroy(o_c);
    h_c = NULL;
    n_c = NULL;
    o_c = NULL;

    char *arr_c[BIG_NUM];
    BST* rand_tree_c = bst_create(_cmp_abs_char);
    for (int i = 0; i < BIG_NUM; i++) {
        arr_c[i] = (char*)malloc(sizeof(char));
        assert(arr_c[i] != NULL);
        *arr_c[i] = (char)(rand() % 256 - 128);      
        Pointer result = bst_insert(rand_tree_c, arr_c[i]);
    }
    size_t size_c = bst_size(rand_tree_c);
    assert(size_c <= BIG_NUM);
    assert(size_c <= 129);                          
    for (int i = 0; i < BIG_NUM; i++) {
        Pointer result = bst_delete(rand_tree_c, arr_c[i]);
    }
    size_c = bst_size(rand_tree_c);
    assert(size_c == 0);
    bst_destroy(rand_tree_c);
    for (int i = 0; i < BIG_NUM; i++) {
        free(arr_c[i]);
    }
}