#include "lifo.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>

//return new lifo w/ spec capacity
lifo newLifo(int capacity){
    if(capacity <= 0){
        return NULL;
    }
    lifo new_lifo = malloc(sizeof(*new_lifo));
    if(new_lifo == NULL){
        return NULL;
    }
    new_lifo->capacity = capacity;
    new_lifo->inUse = 0;
    new_lifo->data = calloc((size_t)capacity,sizeof(*new_lifo->data));
    if(new_lifo->data == NULL){
        free(new_lifo);
        return NULL;
    }
    return new_lifo;
}

//deletes lifo
void deleteLifo(lifo q){
    if(q == NULL){
        return;
    }
    free(q->data);
    free(q);
    
}

//returns whether q is empty -- 1 = Ture 0 = false
int isEmptyLifo(lifo q){
    if(q == NULL){
        return -1;
    }
    // printf("I made it here\n");
    if (q->inUse == 0){
        // printf("I made it here\n");
        return 1;
    }
    else{
        return 0;
    }
}

//Add's element to to lifo, returns 0 if success returns -1 if could not add to lifo
int putLifo(lifo q, void * e){
    if (q == NULL || e == NULL){
        return -1;
    }
    if(q->capacity == q->inUse){
        return -1;
    }
    q->data[(q->inUse)++] = e;
    return 0;
}

/*sets e to point to the last element of q and removes the element from q, 
returns 0 if successful
returns -1 if e is NULL
return -2 if q is empty and set *e = NULL
*/
int getLifo(lifo q, void ** e){
    if(q == NULL || e == NULL){
        return -1;
    }
    if(q->inUse == 0){
        *e = NULL;
        return -2;
    }
    *e = q->data[--q->inUse];
    return 0;
}

/*Prints the elements of q in order, requires a printFn which is a user provided function
returns 0 on sucess
returns -1 if f or q is NULL*/
int printLifo(lifo q, printFn f){
    if(f == NULL || q == NULL){
        return -1;
    }
    if(isEmptyLifo(q)){
        printf("lifo is empty\n");
        return 0;
    }
    for(int i = 0; i <(int)q->inUse; i++){
        f(q->data[i]);
        printf(" ");
    }
    printf("\n");
    return 0;
}
