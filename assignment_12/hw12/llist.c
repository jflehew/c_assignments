#include <stdio.h>
#include <stdlib.h>

#include "llist.h"

/* Private node ADT. */

typedef struct _node node;

struct _node {
  node * next;
  void * e;
};

static node * newNode(void * e) {
  node * n  = malloc(sizeof(node));
  if (!n) return NULL;
  n->next = NULL;
  n->e = e;
  return n;
}

static void deleteNode(node * n) {
  free(n);
}

/* Linked list library. */

struct _llist {
  node * head;
};

llist * newLList(void) {
  llist * ll = malloc(sizeof(llist));
  if (!ll) return NULL;
  ll->head = NULL;
  return ll;
}

void deleteLList(llist * ll) {
  if (!ll) return;
  node * n = ll->head;
  while (n) {
    node * next = n->next;
    deleteNode(n);
    n = next;
  }
  free(ll);
}

int isEmptyLList(llist const * ll) {
  if (!ll) return 0;
  return(ll->head == NULL);
}

int putLList(llist * ll, void * e) {
  node * n;
  if (!ll) return -1;
  n = newNode(e);
  if (!n) return -1;
  n->next = ll->head;
  ll->head = n;
  return 0;
}

int getLList(llist * ll, void ** e) {
  node * n;
  if (!ll || !e) return -1;
  if (ll->head == NULL) { /* nothing to get */
    *e = NULL;
    return -2;
  }
  n = ll->head;
  *e = n->e; /* write element */
  ll->head = n->next;
  deleteNode(n);
  return 0;
}

int peekLList(llist const * ll, void ** e) {
  if (!ll || !e) return -1;
  if (ll->head == NULL) {
    /* Nothing to get. */
    *e = NULL;
    return -2;
  }
  *e = ll->head->e; /* write element */
  return 0;
}

int printLList(llist const * ll, printFn f) {
  node * n;
  int cnt;
  if (!ll || !f) return -1;

  cnt = 0;
  for (n = ll->head; n != NULL; n = n->next) {
    /* Print the index of the element. */
    cnt++;
    printf(" %d:", cnt);
    /* Call user-provided f to print the element. */
    f(n->e);
  }
  printf("\n");
  return 0;
}

int zip(llist * ll1, llist * ll2, llist * ll3) {
  /* Your code goes here. */
  if(!ll1 || !ll2 || !ll3){
    return -1;
  }
  if(!isEmptyLList(ll3)){
    return -1;
  }
  if(ll1 == ll3 || ll2 == ll3){
    return -1;
  }
  node * head;
  while(ll1->head || ll2->head){
    if(ll1->head){
      putLList(ll3, ll1->head->e);
      head = ll1->head->next;
      deleteNode(ll1->head);
      ll1->head = head;
    }
    if(ll2->head){
      putLList(ll3, ll2->head->e);
      head = ll2->head->next;
      deleteNode(ll2->head);
      ll2->head = head;
    }
  }
  return 0;
}

int unzip(llist * ll1, llist * ll2, llist * ll3){ 
  /* Your code goes here. */
  if(!ll1 || !ll2 || !ll3){
    return -1;
  }
  if(!isEmptyLList(ll2) || !isEmptyLList(ll3)){
    return -1;
  }
  if(ll1 == ll2 || ll1 == ll3){
    return -1;
  }
  node * head;
  while(ll1->head){
    putLList(ll2, ll1->head->e);
    head = ll1->head->next;
    deleteNode(ll1->head);
    ll1->head = head;
    if(!ll1->head){
      break;
    }
    putLList(ll3, ll1->head->e);
    head = ll1->head->next;
    deleteNode(ll1->head);
    ll1->head = head;
  }
  return 0;
}


    