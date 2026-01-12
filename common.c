#include "common.h"
#include <stdlib.h>
#include <stdio.h>

/*
 * insert_first():
 * Inserts a new node at the beginning of the doubly linked list.
 */
void insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = malloc(sizeof(Dlist));

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    /* If list is empty */
    if (*head == NULL && *tail == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        new_node->next = *head;
        (*head)->prev = new_node;
        *head = new_node;
    }
}

/*
 * insert_last():
 * Inserts a new node at the end of the doubly linked list.
 */
void insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = malloc(sizeof(Dlist));

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    /* If list is empty */
    if (*head == NULL && *tail == NULL)
    {
        *head = new_node;
        *tail = new_node;
    }
    else
    {
        new_node->prev = *tail;
        (*tail)->next = new_node;
        *tail = new_node;
    }
}

/*
 * print_list():
 * Prints the number stored in the linked list.
 */
int print_list(Dlist **head,char c)
{
    Dlist *temp = *head;
    printf("---------------------------------------------------------------------\n");
    printf("\n");
    printf("ANSWER : ");
    if(c == '-') printf("-");
    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
    printf("\n---------------------------------------------------------------------\n");

    return 0;
}
