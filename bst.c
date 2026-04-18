#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"
bst *bst_create(char* key, int value){
    bst *node;
    node = malloc(sizeof(*node));
    if (node != NULL) {
        node->key = key;
        node->value = value;
        node->l = NULL;
        node->r = NULL;
    }
    return node;
}
/*
void bst_add(bst *tree, char* key,int value){
    bst *parent, *node;
    if (tree == NULL)
        return;
    parent=NULL;
    bst *cur = tree;
    for (parent = tree; tree != NULL;) {
        parent = tree;
        if (strcmp(key, tree->key) < 0)
            tree = tree->l;
        else if (strcmp(key, tree->key) > 0)
            tree = tree->r;
        else
            return;
    }
    node = bst_create(key, value);
    if (key < parent->key)
        parent->l = node;
    else
        parent->r = node;
}
*/
void bst_add(bst *tree, char* key, int value) {
    if (tree == NULL) {
        return;
    }
    bst *parent = NULL;
    bst *curr = tree;
    int cmp;
    while (curr != NULL) {
        cmp = strcmp(key, curr->key);
        if (cmp < 0) {
            parent = curr;
            curr = curr->l;
        } else if (cmp > 0) {
            parent = curr;
            curr = curr->r;
        } else {
            return;
        }
    }
    bst *node = bst_create(key, value);
    if (node == NULL) return;
    cmp = strcmp(key, parent->key);
    if (cmp < 0)
        parent->l = node;
    else
        parent->r = node;
}


bst *bst_lookup(bst *tree, char* key){
    while (tree != NULL) {
        int cmp = strcmp(key, tree->key);
        if (cmp == 0) {
            return tree;
        } 
        else if (cmp < 0) {
            tree = tree->l;
        } 
        else {
            tree = tree->r;
        }
    }
    return tree;
}
bst *bst_min(bst *tree){
    if (tree == NULL)
        return NULL;
    while (tree->l != NULL)
        tree = tree->l;
    return tree;
}
bst *bst_max(bst *tree){
    if (tree == NULL)
        return NULL;
    while (tree->r != NULL)
        tree = tree->r;
    return tree;
}

bst *bst_remove(bst* tree, char* key){
    if(tree == NULL) return NULL;

    int cmp = strcmp(key, tree->key);
    if (cmp < 0) {
        tree->l = bst_remove(tree->l, key);
    } 
    else if (cmp > 0) {
        tree->r = bst_remove(tree->r, key);
    } 
    else {
        if (tree->l == NULL) {
            bst *temp = tree->r;
            free(tree->key);
            free(tree);
            return temp;
        }
        else if (tree->r == NULL) {
            bst *temp = tree->l;
            free(tree->key);
            free(tree);
            return temp;
        }
        else {
            bst *succ = bst_min(tree->r);
            size_t len = strlen(succ->key);
            char *new_key = malloc(len + 1);
            if (new_key != NULL) {
                strcpy(new_key, succ->key);
                free(tree->key);
                tree->key = new_key;
                tree->value = succ->value;
            }
            tree->r = bst_remove(tree->r, succ->key);
        }
    }
    return tree;
}

static void bst_free_nodes(bst *tree){
    if(tree==NULL) return;
    bst_free_nodes(tree->l);
    bst_free_nodes(tree->r);
    free(tree);
}
void bst_dest(bst **tree){
    if(tree == NULL || *tree == NULL)
        return;
    bst_free_nodes(*tree);
    *tree = NULL;    
}

#include <stdio.h>

// Рекурсивная функция с параметром глубины
static void bst_print_struct(bst *tree, int depth) {
    if (tree == NULL) return;

    // Сначала правое поддерево (чтобы оно оказалось выше при печати)
    bst_print_struct(tree->r, depth + 1);

    // Отступы
    for (int i = 0; i < depth; i++) printf("    ");

    // Печать узла
    printf("├── \"%s\" => %d\n",
           tree->key ? tree->key : "(null)", tree->value);

    // Затем левое поддерево
    bst_print_struct(tree->l, depth + 1);
}

// Обёртка для удобного вызова
void bst_display(bst *tree) {
    if (tree == NULL) {
        printf("Дерево пусто.\n");
        return;
    }
    printf("--- Структура BST ---\n");
    bst_print_struct(tree, 0);
    printf("---------------------\n");
}



