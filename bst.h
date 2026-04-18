#ifndef BST_H
#define BST_H
#include <stdio.h>
#include <stdlib.h>

typedef struct bst {
    char* key;
    int value;
    struct bst *l;
    struct bst *r;
} bst;

bst *bst_create(char* key, int value);
void bst_add(bst *tree, char* key, int value);
bst *bst_lookup(bst *tree, char* key);
bst *bst_min(bst *tree);
bst *bst_max(bst *tree);
bst *bst_remove(bst *tree, char* key);
static void bst_free_nodes(bst *tree);
void bst_dest(bst **tree);


#endif
