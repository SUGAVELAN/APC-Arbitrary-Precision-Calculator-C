#ifndef STRUCT_DETAIL
#define STRUCT_DETAIL

#include<stdio.h>
typedef struct node
{
    struct node*prev;
    int data;
    struct node*next;
}Dlist;




void insert_first(Dlist**head,Dlist**tail,int data);
void insert_last(Dlist**head,Dlist**tail,int data);
int print_list(Dlist**head,char c);

#endif