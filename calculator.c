#include "calculator.h"
#include "common.h"
#include <stdlib.h>

/* ================= ADDITION ================= */
/*
 * add():
 * Adds two big numbers represented as doubly linked lists.
 * Traverses from tail (LSB) to head (MSB) and handles carry.
 */
void add(Dlist **tail1, Dlist **tail2,
         Dlist **tail_r, Dlist **head_r)
{
    Dlist *num1_tail = *tail1;   // LSB of first number
    Dlist *num2_tail = *tail2;   // LSB of second number
    int carry = 0;
    int sum_digit;

    while (num1_tail != NULL || num2_tail != NULL)
    {
        sum_digit = carry;

        if (num1_tail)
        {
            sum_digit += num1_tail->data;
            num1_tail = num1_tail->prev;
        }

        if (num2_tail)
        {
            sum_digit += num2_tail->data;
            num2_tail = num2_tail->prev;
        }

        if (sum_digit > 9)
        {
            insert_first(head_r, tail_r, sum_digit % 10);
            carry = 1;
        }
        else
        {
            insert_first(head_r, tail_r, sum_digit);
            carry = 0;
        }
    }

    if (carry)
        insert_first(head_r, tail_r, carry);
}

/* ================= SUBTRACTION ================= */
/*
 * sub():
 * Subtracts second big number from first (num1 - num2).
 * Assumes num1 >= num2.
 * Handles borrow propagation and removes leading zeros.
 */
void sub(Dlist **tail1, Dlist **tail2,
         Dlist **tail_r, Dlist **head_r)
{
    Dlist *num1_tail = *tail1;
    Dlist *num2_tail = *tail2;
    int diff_digit, sub_digit;

    while (num1_tail)
    {
        sub_digit = (num2_tail) ? num2_tail->data : 0;

        if (num1_tail->data < sub_digit)
        {
            diff_digit = (num1_tail->data + 10) - sub_digit;

            // Borrow propagation (handles cases like 1000 - 1)
            Dlist *borrow = num1_tail->prev;
            while (borrow && borrow->data == 0)
            {
                borrow->data = 9;
                borrow = borrow->prev;
            }
            if (borrow)
                borrow->data--;

            insert_first(head_r, tail_r, diff_digit);
        }
        else
        {
            diff_digit = num1_tail->data - sub_digit;
            insert_first(head_r, tail_r, diff_digit);
        }

        num1_tail = num1_tail->prev;
        if (num2_tail)
            num2_tail = num2_tail->prev;
    }

    // Remove leading zeros
    while (*head_r && (*head_r)->data == 0 && (*head_r)->next)
    {
        Dlist *tmp = *head_r;
        *head_r = (*head_r)->next;
        (*head_r)->prev = NULL;
        free(tmp);
    }
}

/* ================= MULTIPLICATION ================= */
/*
 * mul():
 * Multiplies two big numbers using digit-by-digit multiplication.
 * Partial results are shifted and accumulated using addition.
 */
void mul(Dlist **head1, Dlist **tail1,
         Dlist **head2, Dlist **tail2,
         Dlist **head_r, Dlist **tail_r)
{
    Dlist *num1_tail = *tail1;
    Dlist *num2_tail = *tail2;

    Dlist *final_head = NULL, *final_tail = NULL;
    Dlist *part1_head = NULL, *part1_tail = NULL;
    Dlist *part2_head = NULL, *part2_tail = NULL;

    Dlist **curr_head = NULL, **curr_tail = NULL;

    int carry, product_digit;
    int shift = 0;
    int phase = 1;

    while (num2_tail)
    {
        // Choose partial buffer
        if (phase == 1)
        {
            curr_head = &part1_head;
            curr_tail = &part1_tail;
            phase++;
        }
        else if (phase == 2)
        {
            curr_head = &part2_head;
            curr_tail = &part2_tail;
            phase++;
        }
        else
        {
            add(&part1_tail, &part2_tail, &final_tail, &final_head);
            part1_head = final_head;
            part1_tail = final_tail;
            part2_head = part2_tail = NULL;
            final_head = final_tail = NULL;

            curr_head = &part2_head;
            curr_tail = &part2_tail;
        }

        carry = 0;

        // Shift partial result
        for (int i = 0; i < shift; i++)
            insert_first(curr_head, curr_tail, 0);

        Dlist *iter = num1_tail;
        while (iter)
        {
            product_digit = (iter->data * num2_tail->data) + carry;
            carry = product_digit / 10;
            insert_first(curr_head, curr_tail, product_digit % 10);
            iter = iter->prev;
        }

        if (carry)
            insert_first(curr_head, curr_tail, carry);

        shift++;
        num2_tail = num2_tail->prev;
    }

    if (part1_tail && part2_tail)
    {
    add(&part1_tail, &part2_tail, &final_tail, &final_head);

    *head_r = final_head;
    *tail_r = final_tail;
    }
    else{
    *head_r = part1_head;
    *tail_r = part1_tail;
    }
    }
    

/* ================= COMPARE ================= */
/*
 * compare():
 * Compares two big numbers.
 * Returns 1 if num1 > num2, -1 if num1 < num2, 0 if equal.
 */
int compare(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *t1 = head1, *t2 = head2;

    while (t1) { len1++; t1 = t1->next; }
    while (t2) { len2++; t2 = t2->next; }

    if (len1 > len2) return 1;
    if (len1 < len2) return -1;

    t1 = head1; t2 = head2;
    while (t1 && t2)
    {
        if (t1->data > t2->data) return 1;
        if (t1->data < t2->data) return -1;
        t1 = t1->next;
        t2 = t2->next;
    }
    return 0;
}

/* ================= DIVISION / MOD ================= */
/*
 * div_h():
 * Performs division using repeated subtraction.
 * flag = 0 → quotient
 * flag = 1 → remainder
 */
void div_h(Dlist **head1, Dlist **tail1,
           Dlist **head2, Dlist **tail2,
           Dlist **head_r, Dlist **tail_r,
           int flag)
{
    Dlist *quot_head = NULL, *quot_tail = NULL;
    insert_last(&quot_head, &quot_tail, 0);

    Dlist *one_head = NULL, *one_tail = NULL;
    insert_last(&one_head, &one_tail, 1);

    Dlist *diff_head = NULL, *diff_tail = NULL;

    while (compare(*head1, *head2) >= 0)
    {
        sub(tail1, tail2, &diff_tail, &diff_head);

        *head1 = diff_head;
        *tail1 = diff_tail;
        diff_head = diff_tail = NULL;

        add(&quot_tail, &one_tail, tail_r, head_r);
        quot_head = *head_r;
        quot_tail = *tail_r;
        *head_r = *tail_r = NULL;
    }

    if (flag == 0)
    {
        *head_r = quot_head;
        *tail_r = quot_tail;
    }
    else
    {
        *head_r = *head1;
        *tail_r = *tail1;
    }
}
