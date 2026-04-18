#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include "bst.h"
#include "bst.c"
#include "htb.h"
#include "htb.c"
#define LEN 30

void exp1();
void exp_5();
void exp_6_1();
void exp_6_2();

int main(){

    puts(">>>>>>>");
    //htb_pr(htb);
    
//    exp1();
//    exp_5();
    exp_6_1();
    exp_6_2();
    htb_clear(htb);
    return EXIT_SUCCESS;
}

void exp1(){
    htb_init(htb);
    int i;
    FILE *f = fopen("t.txt", "r");
    char **keys = malloc(HASHTAB_SIZE*sizeof(char*));
    size_t count = 0;
    size_t cap = HASHTAB_SIZE;
    char buf[LEN];

    while(fscanf(f, "%30s", buf)==1){
        if(count == cap){
            cap *= 2;
            char **temp = realloc(keys, cap*sizeof(char*));
            keys = temp;
        }
        keys[count] = malloc((strlen(buf) + 1)*sizeof(char));
        strcpy(keys[count], buf);
        ++count;
    }
    fclose(f);
    /*for(size_t i = 0; i<count; ++i){
        printf("[%zu] %s\n", i, keys[i]);
    }*/
    printf("Прочитано слов: %zu\n", count);
    
    for(i = 0; i < HASHTAB_SIZE; i++){
        htb_add(htb, keys[i], i*3);
    
    }
///////////////////////////////////////////////////////////
    struct timespec start, end;
    int acc;
    volatile listnode* search;
    double result = 0.0;
    for(i=0; i<=HASHTAB_SIZE; i++){
        htb_add(htb, keys[i], i);

        if(i%20000 == 0){
            result = 0.0;
            char *fir = keys[i];
            for(acc = 0; acc <= 100000; acc++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                search = htb_lookup(htb, "ZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);

                result += get_t(start, end);
            } 
            double tr = result / 100000.0;
            printf("Время поиска в HTB при %d элементах: %.6f микросекунд\n", i, tr);
        }
    }
//////////////////////////////////////////////////////////////    
    puts("");
    result = 0.0;
    bst *tree = bst_create(keys[0], 0);
    volatile bst *node;
    for(i=1; i <= HASHTAB_SIZE; i++){
        bst_add(tree, keys[i], i);
        if(i%20000 == 0){
            result = 0.0;
            char *s_key = keys[i];
            for(int j = 0; j<=100000; j++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                node = bst_lookup(tree, "ZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                result += get_t(start, end);
            }
            double tr = result/ 100000.0;
            printf("Время поиска в BST при %d элементах: %.6f микросекунд\n",i,tr);

        }
    }

//    bst_display(tree);

    bst_dest(&tree);
    for(size_t i = 0; i < count; ++i){
        free(keys[i]);
    }
    free(keys);
}

void exp_5(){
    int i;
    struct timespec start, end;
    FILE *f = fopen("out.txt", "r");
    char **hud = malloc(HASHTAB_SIZE*sizeof(char*));
    size_t count = 0;
    size_t cap = HASHTAB_SIZE;
    char buf[LEN];

    while(fscanf(f, "%30s", buf)==1){
        if(count == cap){
            cap *= 2;
            char **temp = realloc(hud, cap*sizeof(char*));
            hud = temp;
        }
        hud[count] = malloc((strlen(buf) + 1)*sizeof(char));
        strcpy(hud[count], buf);
        ++count;
    }
    fclose(f);
    /*for(size_t i = 0; i<count; ++i){
        printf("[%zu] %s\n", i, keys[i]);
    }*/
    printf("Прочитано слов: %zu\n", count);
/////////////////////////////////////////////////////////////////
    FILE *f2 = fopen("t.txt", "r");
    char **luc = malloc(HASHTAB_SIZE*sizeof(char*));
    count = 0;

    while(fscanf(f, "%30s", buf)==1){
        if(count == cap){
            cap *= 2;
            char **temp = realloc(luc, cap*sizeof(char*));
            luc = temp;
        }
        luc[count] = malloc((strlen(buf) + 1)*sizeof(char));
        strcpy(luc[count], buf);
        ++count;
    }
    fclose(f);
    /*for(size_t i = 0; i<count; ++i){
        printf("[%zu] %s\n", i, keys[i]);
    }*/
/////////////////////////////////////////////////////////////////
    bst *tr1 = bst_create(hud[0], 0);
    bst *tr2 = bst_create(luc[0], 0);
    double res = 0.0;
    volatile bst *node;
    puts("=====Худший случай!=====");
    for(i=0; i<=HASHTAB_SIZE; i++){
        bst_add(tr1, hud[i], i);
        if(i%20000 == 0){
            for(int j =0; j<=100000; j++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                node = bst_max(tr1);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                res += get_t(start, end);
            }
            printf("Время для MAX при %d элементах: %.6f микросекунд\n", i, res/100000.0);
        }
    }
    puts("");
    
/////////////////////////////////////////////////////////////////
    res = 0.0;
    puts("=====Средний случай!=====");
    for(i=0; i<=HASHTAB_SIZE; i++){
        bst_add(tr2, luc[i], i);
        if(i%20000 == 0){
            for(int j = 0; j <= 100000; j++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                node = bst_max(tr2);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                res += get_t(start, end);
            }
            printf("Время для MAX при %d элементах: %.6f микросекунд\n", i, res/100000.0);
        }
    }
    
    bst_dest(&tr1);
    bst_dest(&tr2);
    for(size_t i = 0; i < count; ++i){
        free(luc[i]);
        free(hud[i]);
    }
    free(hud);
    free(luc);

}

void exp_6_1(){
    htb_init(htb);
    int i;
    FILE *f = fopen("t.txt", "r");
    char **keys = malloc(HASHTAB_SIZE*sizeof(char*));
    size_t count = 0;
    size_t cap = HASHTAB_SIZE;
    char buf[LEN];

    while(fscanf(f, "%30s", buf)==1){
        if(count == cap){
            cap *= 2;
            char **temp = realloc(keys, cap*sizeof(char*));
            keys = temp;
        }
        keys[count] = malloc((strlen(buf) + 1)*sizeof(char));
        strcpy(keys[count], buf);
        ++count;
    }
    fclose(f);
    /*for(size_t i = 0; i<count; ++i){
        printf("[%zu] %s\n", i, keys[i]);
    }*/
    printf("Прочитано слов: %zu\n", count);
    
/*    for(i = 0; i < HASHTAB_SIZE; i++){
        htb_add(htb, keys[i], i*3);
    
    }*/
//////////////////////////////////////////////////////////////////    
    struct timespec start, end;
    int acc;
    volatile listnode* search;
    double result = 0.0;
    for(i=0; i<=HASHTAB_SIZE; i++){
        htb_add(htb, keys[i], i);

        if(i%20000 == 0){
            result = 0.0;
            char *fir = keys[i];
            for(acc = 0; acc <= 100000; acc++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                search = htb_lookup(htb, "ZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);

                result += get_t(start, end);
            } 
            double tr = result / 100000.0;
            printf("Jenkins при %d элементах: %.6f мкс, Коллизий: %u\n", i, tr, coliz);
        }
    }
    coliz = 0;
    for(size_t i = 0; i < count; ++i){
        free(keys[i]);
    }
    free(keys);

}
void exp_6_2(){
    htb_init(htb);
    int i;
    FILE *f = fopen("t.txt", "r");
    char **keys = malloc(HASHTAB_SIZE*sizeof(char*));
    size_t count = 0;
    size_t cap = HASHTAB_SIZE;
    char buf[LEN];

    while(fscanf(f, "%30s", buf)==1){
        if(count == cap){
            cap *= 2;
            char **temp = realloc(keys, cap*sizeof(char*));
            keys = temp;
        }
        keys[count] = malloc((strlen(buf) + 1)*sizeof(char));
        strcpy(keys[count], buf);
        ++count;
    }
    fclose(f);
    /*for(size_t i = 0; i<count; ++i){
        printf("[%zu] %s\n", i, keys[i]);
    }*/
    printf("Прочитано слов: %zu\n", count);
    
/*    for(i = 0; i < HASHTAB_SIZE; i++){
        htb_add(htb, keys[i], i*3);
    
    }*/
//////////////////////////////////////////////////////////////////    
    struct timespec start, end;
    int acc;
    volatile listnode* search;
    double result = 0.0;
    for(i=0; i<=HASHTAB_SIZE; i++){
        htb_add_kr(htb, keys[i], i);

        if(i%20000 == 0){
            result = 0.0;
            char *fir = keys[i];
            for(acc = 0; acc <= 100000; acc++){
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                search = htb_lookup(htb, "ZZZZZZZZZZZZZZZZZZZZZZZZZZZZ");
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);

                result += get_t(start, end);
            } 
            double tr = result / 100000.0;
            printf("KR при %d элементах: %.6f мкс, Коллизий: %u\n", i, tr, coliz);
        }
    }
    coliz = 0;

    for(size_t i = 0; i < count; ++i){
        free(keys[i]);
    }
    free(keys);

}
