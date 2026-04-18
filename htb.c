#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "htb.h"

UI coliz = 0;
UI htb_hash(char *s){//jenkins
    UI h = 0;
    while(*s){
        h += (unsigned int)*s++;
        h += (h<<10);
        h ^= (h>>6);
    }
    h += (h<<3);
    h ^= (h>>11);
    h += (h<<15);
    return h % HASHTAB_SIZE;
}

UI KRh(char *key){
   UI h = 0; 
   UI hash_mul = 31;
   while(*key) 
       h = h*hash_mul + (UI)*key++;
   return h%HASHTAB_SIZE; 
}

double get_t(struct timespec start, struct timespec end) {
   long long seconds = end.tv_sec - start.tv_sec;
   long long nanoseconds = end.tv_nsec - start.tv_nsec;
 
   long long total_ns = seconds * 1000000000LL + nanoseconds;

    return (double)total_ns / 1000.0;
}
int32_t getrand(int min, int max)
{
    return (int32_t)rand() / (RAND_MAX + 1.0) * (max - min) + min;
}


void htb_init(listnode **htb){
    int i;
    for(i=0; i<HASHTAB_SIZE; i++){
        htb[i]= NULL;
    }
}
void htb_add(listnode **htb, char *key, int value){ //use jenkins
    listnode *node;
    int index = htb_hash(key);
    listnode *cur = htb[index];
    while(cur != NULL){
        if(strcmp(cur->key, key)==0){
           cur->value = value;
           return;
        }
        cur=cur->next;
    } 
    if(htb[index] != NULL){
        coliz++;
    }
    node = malloc(sizeof(*node));
    if(node != NULL){
        node->key = key;
        node->value = value;
        node->next = htb[index];
        htb[index] = node;
    }
}
void htb_add_kr(listnode **htb, char *key, int value){ //use jenkins
    listnode *node;
    int index = KRh(key);
    listnode *cur = htb[index];
    while(cur != NULL){
        if(strcmp(cur->key, key)==0){
           cur->value = value;
           return;
        }
        cur=cur->next;
    } 
    if(htb[index] != NULL){
        coliz++;
    }
    node = malloc(sizeof(*node));
    if(node != NULL){
        node->key = key;
        node->value = value;
        node->next = htb[index];
        htb[index] = node;
    }
}
listnode* htb_lookup(listnode** htb, char *key){ //use jenkins
    listnode* node;
    int index = htb_hash(key);
    for(node=htb[index]; node!=NULL; node = node->next){
        //printf("Key: %s\n", node->key);
        if(0==strcmp(node->key, key)){
            return node;
        }
    }
    return NULL;
}
listnode* htb_lookup_kr(listnode** htb, char *key){ //use jenkins
    listnode* node;
    int index = KRh(key);
    for(node=htb[index]; node!=NULL; node = node->next){
        //printf("Key: %s\n", node->key);
        if(0==strcmp(node->key, key)){
            return node;
        }
    }
    return NULL;
}
void htb_delete(listnode **htb, char *key){
    listnode *node, *prev = NULL;
    int i = htb_hash(key);
    for(node=htb[i]; node != NULL; node = node->next){
        if(0 == strcmp(node->key, key)){
            if(prev == NULL)
                htb[i] = node->next;
            else
                prev->next = node->next;
            free(node);
            return;
        }
        prev = node;
    }
}
void htb_clear(listnode **htb){
    listnode *node = NULL;
    int i;
    for(i = 0; i < HASHTAB_SIZE; i++){
        listnode *cur = htb[i];
        while(cur != NULL){
            listnode *next = cur->next;
            free(cur);
            cur = next;
        }
        htb[i] = NULL;
    }
}
void htb_pr(listnode **htb){
    int i;
        puts(">>>>>");
    for(i = 0; i< HASHTAB_SIZE; i++){
        listnode *cur = htb[i];
        while(cur){
            printf("Index:  %d\n", i);
            printf("Addres: %p\n", cur);
            printf("Next:   %p\n", cur->next);
            printf("Key:    %s\n", cur->key);
            printf("Value:  %d\n", cur->value);
            puts("");
            cur=cur->next;
        }
    }
}
