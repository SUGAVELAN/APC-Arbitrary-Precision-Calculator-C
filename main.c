#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "common.h"
#include "calculator.h"

/* Global lists for operands and result */
Dlist *head1 = NULL, *tail1 = NULL;
Dlist *head2 = NULL, *tail2 = NULL;
Dlist *head_r = NULL, *tail_r = NULL;

int main(int argc, char *argv[])
{
    int len_operand1, len_operand2;
    int digit;

    if (argc != 4)
    {
    printf("\n---------------------------------------------------------------------\n");
    printf("\nUsage: ./a.out <operand1> <operator> <operand2>\n");
    printf("\n---------------------------------------------------------------------\n");
    return 0;
    }

    if (strlen(argv[2]) != 1 ||
   (argv[2][0] != '+' && argv[2][0] != '-' &&
    argv[2][0] != 'x' && argv[2][0] != '/' &&
    argv[2][0] != '%'))
    {
    printf("\n---------------------------------------------------------------------\n");
    printf("\nINVALID OPERATOR\n");
    printf("\n---------------------------------------------------------------------\n");
    return 0;
    }

    /* Length of operands */
    len_operand1 = strlen(argv[1]);
    len_operand2 = strlen(argv[3]);

    /* Build first number list */
    for (int i = 0; i < len_operand1; i++)
    {
        if(!(argv[1][i]>='0' && argv[1][i]<='9')){
            printf("\n---------------------------------------------------------------------\n");      
            printf("\nERROR : ENTER VALID NUMBER\n");
            printf("\n---------------------------------------------------------------------\n");
                    
            return 0;
        }
        digit = argv[1][i] - '0';
        insert_last(&head1, &tail1, digit);
    }

    /* Build second number list */
    for (int i = 0; i < len_operand2; i++)
    {
        if(!(argv[3][i]>='0' && argv[3][i]<='9')){
            printf("\n---------------------------------------------------------------------\n");      
            printf("\nERROR : ENTER VALID NUMBER\n");
            printf("\n---------------------------------------------------------------------\n");
            return 0;
        }
        digit = argv[3][i] - '0';
        insert_last(&head2, &tail2, digit);
    }

     // Remove leading zeros
    while (head1 && head1->data == 0 && head1->next)
    {
        Dlist *tmp = head1;
        head1 = head1->next;
        head1->prev = NULL;
        free(tmp);
    }
    while (head2 && head2->data == 0 && head2->next)
    {
        Dlist *tmp = head2;
        head2 = head2->next;
        head2->prev = NULL;
        free(tmp);
    }
    if(head1 && head1->next == NULL) tail1 = head1;
    if(head2 && head2->next == NULL) tail2 = head2;

    //Updating legth of number1 and number2 after removing leading zeros
    int count_1=0,
        count_2=0;
        Dlist*temp_head1=head1;
        Dlist*temp_head2=head2;
    while(temp_head1){
        count_1++;
        temp_head1=temp_head1->next;
    }
    while(temp_head2){
        count_2++;
        temp_head2=temp_head2->next;
    }
    len_operand1=count_1;
    len_operand2=count_2;

 

    /* Select operation */
    switch (argv[2][0])
    {
        case '+':
            add(&tail1, &tail2, &tail_r, &head_r);
            print_list(&head_r,'\0');
            break;

        case '-':
            if (len_operand1 > len_operand2)
            {
                sub(&tail1, &tail2, &tail_r, &head_r);
                print_list(&head_r,'\0');
            }
            else if (len_operand1 < len_operand2)
            {
                sub(&tail2, &tail1, &tail_r, &head_r);
                //printf("-");
                print_list(&head_r, '-');
            }
            else
            {
                if (strcmp(argv[1], argv[3]) == 0)
                {
                    printf("\n---------------------------------------------------------------------\n");
                    printf("\nANSWER : 0\n");
                    printf("\n---------------------------------------------------------------------\n");
                }
                else if (strcmp(argv[1], argv[3]) > 0)
                {
                    sub(&tail1, &tail2, &tail_r, &head_r);
                    print_list(&head_r,'\0');
                }
                else
                {
                    sub(&tail2, &tail1, &tail_r, &head_r);
                    //printf("-");
                    print_list(&head_r,'-');
                }
            }
            break;

        case 'x':
            if((head1 && head1->data==0 && head1->next==NULL)||
               (head2 && head2->data==0 && head2->next==NULL))
            {
                printf("\n---------------------------------------------------------------------\n");
                printf("\nANSWER : 0\n");
                printf("\n---------------------------------------------------------------------\n");
                
            }
            else
            {
            mul(&head1, &tail1, &head2, &tail2, &head_r, &tail_r);
            print_list(&head_r,'\0');
            }
            break;

        case '/':
            /* Division by zero check */
            if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
            {
                printf("\n---------------------------------------------------------------------\n");
                printf("\nError: Division by zero\n");
                printf("\n---------------------------------------------------------------------\n");
                return 0;
            }

            if (len_operand1 > len_operand2)
            {
                div_h(&head1, &tail1, &head2, &tail2, &head_r, &tail_r, 0);
                print_list(&head_r,'\0');
            }
            else if (len_operand1 < len_operand2)
            {//0
                printf("\n---------------------------------------------------------------------\n");
                printf("\nANSWER : 0\n");
                printf("\n---------------------------------------------------------------------\n");
            }
            else
            {
                if (strcmp(argv[1], argv[3]) == 0)
                {//1
                    printf("\n---------------------------------------------------------------------\n");
                    printf("\nANSWER : 1\n");
                    printf("\n---------------------------------------------------------------------\n");  
                }
                else if (strcmp(argv[1], argv[3]) > 0)
                {
                    div_h(&head1, &tail1, &head2, &tail2, &head_r, &tail_r, 0);
                    print_list(&head_r,'\0');
                }
                else
                {//0
                    printf("\n---------------------------------------------------------------------\n");
                    printf("\nANSWER : 0\n");
                    printf("\n---------------------------------------------------------------------\n");
                    
                }
            }
            break;

        case '%':
            /* Division by zero check */
            if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
            {
                printf("\n---------------------------------------------------------------------\n");
                printf("\nError: Division by zero\n");
                printf("\n---------------------------------------------------------------------\n");
                return 0;
            }

            if (len_operand1 > len_operand2)
            {
                div_h(&head1, &tail1, &head2, &tail2, &head_r, &tail_r, 1);
                print_list(&head_r,'\0');
            }
            else if (len_operand1 < len_operand2)
            {
                print_list(&head1,'\0');
            }
            else
            {
                if (strcmp(argv[1], argv[3]) == 0)
                {
                    printf("\n---------------------------------------------------------------------\n");
                    printf("\nANSWER : 0\n");
                    printf("\n---------------------------------------------------------------------\n");
                    
                }
                else if (strcmp(argv[1], argv[3]) > 0)
                {
                    div_h(&head1, &tail1, &head2, &tail2, &head_r, &tail_r, 1);
                    print_list(&head_r,'\0');
                }
                else
                {
                    print_list(&head1,'\0');
                }
            }
            break;

        default:
            printf("\n---------------------------------------------------------------------\n");
            printf("\nInvalid operator\n");
            printf("\n---------------------------------------------------------------------\n");
            break;
    }

    return 0;
}
