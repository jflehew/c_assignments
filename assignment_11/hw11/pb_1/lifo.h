#ifndef _LIFO_H_
#define _LIFO_H_ 
#include <stddef.h>

// type declaration of LIFO ADT
typedef struct {
    size_t capacity;
    size_t inUse;
    void ** data;
}*lifo;

//return new lifo w/ spec capacity
lifo newLifo(int capacity);

//deletes lifo
void deleteLifo(lifo q);

//returns whether q is empty -- 1 = Ture 0 = false
int isEmptyLifo(lifo q);

//Add's element to to lifo, returns 0 if success returns -1 if could not add to lifo
int putLifo(lifo q, void * e);

/*sets e to point to the last element of q and removes the element from q, 
returns 0 if successful
returns -1 if e is NULL
return -2 if q is empty and set *e = NULL
*/
int getLifo(lifo q, void ** e);

/*specifications of user provided printing function*/
typedef void (* printFn)(const void *);

/*Prints the elements of q in order, requires a printFn which is a user provided function
returns 0 on sucess
returns -1 if f or q is NULL*/
int printLifo(lifo q, printFn f);

#endif