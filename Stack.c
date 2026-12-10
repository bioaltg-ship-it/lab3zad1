#include "Stack.H"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
void stack_init(Stack *s)
{
    s->top = NULL;
}
bool stack_is_empty(Stack *top)
{
    return top == NULL;
}
bool stack_push(Stack *s, int value)
{
    StackNode *new_node = (StackNode *)malloc(sizeof(StackNode));
    if (new_node == NULL)
    {
        fprintf(stderr, "Ошибка: не удалось выделить память для узла стека.\n");
        return false;
    }
    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
    return true;
}
bool stack_pop(Stack *top, int *out_value)
{
    if (stack_is_empty(top))
    {
        return false;
    }
    StackNode *temp = top->top;
    if (out_value != NULL)
    {
        *out_value = temp->data;
    }
    top->top = (top->top)->next;
    free(temp);
    return true;
}
bool stack_top(Stack *top, int *out_value)
{
    if (stack_is_empty(top))
    {
        return false;
    }

    if (out_value != NULL)
    {
        *out_value = top->top->data;
    }
    return true;
}
void stack_print(Stack *top)
{
    if (stack_is_empty(top))
    {
        printf("Стек пуст.\n");
        return;
    }
    printf("Стек (вершина -> низ): ");
    StackNode *current = top->top;
    while (current != NULL)
    {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}
void stack_destroy(Stack *top)
{
    int dummy;
    while (!stack_is_empty(top))
    {
        stack_pop(top, &dummy);
    }
}