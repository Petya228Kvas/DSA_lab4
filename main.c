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
void demo();

int main(){

    puts(">>>>>>>");
    //htb_pr(htb);
    
//    exp1();
//    exp_5();
//    exp_6_1();
//    exp_6_2();
    demo();
    htb_clear(htb);
    return EXIT_SUCCESS;
}

void demo(){
       printf("=== Демонстрация работоспособности BST и Hash Table ===\n\n");

    // 1. Инициализация
    htb_init(htb);
    // ⚠️ Важно: ваша реализация bst_remove вызывает free(tree->key), 
    // поэтому ключи ДОЛЖНЫ быть выделены в динамической памяти.
    char* root_key = malloc(strlen("root") + 1);
    strcpy(root_key, "root");
    bst *tree = bst_create(root_key, 0);
    if (!tree) { fprintf(stderr, "Ошибка выделения памяти для корня BST\n"); return; }

    const char *keys[] = {"alpha", "bravo", "charlie", "delta", "echo"};
    int vals[] = {10, 20, 30, 40, 50};
    int n = sizeof(keys) / sizeof(keys[0]);

    // 2. Вставка элементов
    printf("[1] Вставка элементов в обе структуры:\n");
    for (int i = 0; i < n; i++) {
        char *k = malloc(strlen(keys[i]) + 1);
        strcpy(k, keys[i]);
        bst_add(tree, k, vals[i]);
        htb_add(htb, k, vals[i]);
        printf("   Добавлено: '%s' -> %d\n", keys[i], vals[i]);
    }

    // 3. Поиск существующего ключа
    printf("\n[2] Поиск существующего ключа 'charlie':\n");
    bst *b_res = bst_lookup(tree, "charlie");
    listnode *h_res = htb_lookup(htb, "charlie");
    printf("   BST: %s (значение: %d)\n", b_res ? "✅ Найдено" : "❌ Ошибка", b_res ? b_res->value : -1);
    printf("   HTB: %s (значение: %d)\n", h_res ? "✅ Найдено" : "❌ Ошибка", h_res ? h_res->value : -1);

    // 4. Поиск отсутствующего ключа
    printf("\n[3] Поиск отсутствующего ключа 'zulu':\n");
    printf("   BST: %s\n", bst_lookup(tree, "zulu") ? "❌ Ошибка (ложное срабатывание)" : "✅ Корректно (не найден)");
    printf("   HTB: %s\n", htb_lookup(htb, "zulu") ? "❌ Ошибка (ложное срабатывание)" : "✅ Корректно (не найден)");

    // 5. Обновление значения (вставка дубликата)
    printf("\n[4] Обновление значения 'bravo' на 999:\n");
    bst_add(tree, "bravo", 999);
    htb_add(htb, "bravo", 999);
    printf("   Новое значение 'bravo': BST=%d, HTB=%d\n",
           bst_lookup(tree, "bravo")->value,
           htb_lookup(htb, "bravo")->value);

    // 6. Удаление элемента
    printf("\n[5] Удаление ключа 'delta':\n");
    tree = bst_remove(tree, "delta");
    htb_delete(htb, "delta");
    printf("   BST после удаления: %s\n", bst_lookup(tree, "delta") ? "❌ Ошибка" : "✅ Удалено");
    printf("   HTB после удаления: %s\n", htb_lookup(htb, "delta") ? "❌ Ошибка" : "✅ Удалено");

    // 7. Визуализация структуры дерева
    printf("\n[6] Текущая структура BST:\n");
    bst_display(tree);

    // 8. Очистка памяти
    printf("\n[7] Очистка памяти...\n");
    bst_dest(&tree);
    htb_clear(htb);
    printf("=== Демонстрация завершена успешно ===\n\n");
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
