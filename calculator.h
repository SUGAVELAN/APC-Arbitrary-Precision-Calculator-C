#ifndef CALCULATOR_H
#define CALCULATOR_H
#include "common.h"
/* ================= ADDITION ================= */
void add(Dlist**tail1,Dlist**tail2,Dlist**tail_r,Dlist**head_r);
/* ================= SUBTRACTION ================= */
void sub(Dlist**tail1,Dlist**tail2,Dlist**tail_r,Dlist**head_r);
/* ================= MULTIPLICATION ================= */
void mul(Dlist**head1,Dlist**tail1,Dlist**head2,Dlist**tail2,Dlist**head_r,Dlist**tail_r);
/* ================= DIVISION / MOD ================= */
void div_h(Dlist**head1,Dlist**tail1,Dlist**head2,Dlist**tail2,Dlist**head_r,Dlist**tail_r,int flag);
#endif