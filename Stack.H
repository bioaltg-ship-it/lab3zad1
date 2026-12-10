#include <stdbool.h>
#ifndef STACK_H
#define STACK_H
typedef struct StackNode
{
    int data;
    struct StackNode *next;
} StackNode;
typedef struct
{
    StackNode *top;
} Stack;
void stack_init(Stack *s);
void stack_clear(Stack *stack);
bool stack_push(Stack *s, int value);
bool stack_pop(Stack *s, int *out_value);
bool stack_top(Stack *s, int *out_value);
bool stack_is_empty(Stack *s);
void stack_print(Stack *s);
void stack_destroy(Stack *s);
#endif