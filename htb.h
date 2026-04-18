#ifndef HTB_H
#define HTB_H

#define HASHTAB_SIZE 400000

typedef unsigned int UI;

typedef struct listnode{
    char *key;
    int value;
    struct listnode *next;
} listnode; 
listnode *htb[HASHTAB_SIZE];

UI htb_hash(char *key);
UI KRh(char* key);
void htb_init(listnode **htb);
void htb_add(listnode **htb, char *key, int value);
listnode *htb_lookup(listnode **htb, char *key);
void htb_delete(listnode **htb, char *key);
void htb_clear(listnode **htb);
void htb_pr(listnode **htb);

void htb_add_kr(listnode **htb, char *key, int value);
listnode *htb_lookup_kr(listnode **htb, char *key);

double get_t(struct timespec start, struct timespec end);
int32_t getrand(int min, int max);

#endif
