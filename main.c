#include "Stack.H"
#include "Stack.c"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool read_int(const char *prompt, int *value)
{
    char line[128];
    for (;;)
    {
        fputs(prompt, stdout);
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
        {
            return false;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            puts("Слишком длинная строка.");
            continue;
        }
        char *end;
        errno = 0;
        long number = strtol(line, &end, 10);
        if (end != line && errno != ERANGE &&
            number >= INT_MIN && number <= INT_MAX)
        {
            while (isspace((unsigned char)*end))
            {
                ++end;
            }
            if (*end == '\0')
            {
                *value = (int)number;
                return true;
            }
        }
        puts("Введите одно целое число в диапазоне int.");
    }
}
static int check(bool passed, const char *description)
{
    printf("[%s] %s\n", passed ? "OK" : "FAIL", description);
    return passed ? 0 : 1;
}
static void run_tests(void)
{
    Stack test_stack;
    int value = 777;
    int failures = 0;
    stack_init(&test_stack);
    puts("\n=== АВТОМАТИЧЕСКИЕ ТЕСТЫ ===");
    failures += check(stack_is_empty(&test_stack),"Новый стек пуст");
    failures += check(!stack_pop(&test_stack, &value) && value == 777,"pop на пустом стеке не меняет значение");
    failures += check(!stack_top(&test_stack, &value) && value == 777,"top на пустом стеке не меняет значение");
    failures += check(stack_push(&test_stack, 10), "Добавление 10");
    failures += check(stack_push(&test_stack, 20), "Добавление 20");
    failures += check(stack_push(&test_stack, 30), "Добавление 30");
    failures += check(!stack_is_empty(&test_stack),"После добавления стек не пуст");
    failures += check(stack_top(&test_stack, &value) && value == 30,"На вершине находится 30");
    failures += check(stack_pop(&test_stack, &value) && value == 30,"Первым извлекается 30: top не удалил вершину");
    failures += check(stack_pop(&test_stack, &value) && value == 20,"Вторым извлекается 20");
    failures += check(stack_pop(&test_stack, &value) && value == 10,"Третьим извлекается 10");
    failures += check(stack_is_empty(&test_stack),"После извлечения всех элементов стек пуст");
    failures += check(stack_push(&test_stack, -5),"Стек можно использовать повторно");
    failures += check(stack_pop(&test_stack, &value) && value == -5,"Отрицательное число извлекается без изменений");
    failures += check(stack_push(&test_stack, 0),"Добавление элемента перед очисткой");
    stack_clear(&test_stack);
    failures += check(stack_is_empty(&test_stack),"После очистки стек пуст");
    printf("Ошибок: %d\n", failures);
}
int main(void)
{
    Stack stack;
    int command;
    int value;
    bool running = true;
    stack_init(&stack);
    while (running)
    {
        puts("\n=== СТЕК ===\n"
             "1. Добавить элемент (push)\n"
             "2. Извлечь элемент (pop)\n"
             "3. Посмотреть вершину (top)\n"
             "4. Проверить на пустоту\n"
             "5. Вывести все элементы\n"
             "6. Очистить стек\n"
             "7. Запустить автоматические тесты\n"
             "0. Выход");
        if (!read_int("Выбор: ", &command))
        {
            break;
        }
        switch (command)
        {
            case 1:
                if (!read_int("Введите число: ", &value))
                {
                    running = false;
                    break;
                }
                if (stack_push(&stack, value))
                {
                    puts("Элемент добавлен.");
                } else
                {
                    puts("Не удалось выделить память.");
                }
                break;
            case 2:
                if (stack_pop(&stack, &value))
                {
                    printf("Извлечено: %d\n", value);
                } else
                {
                    puts("Стек пуст.");
                }
                break;
            case 3:
                if (stack_top(&stack, &value))
                {
                    printf("Вершина: %d\n", value);
                } else
                {
                    puts("Стек пуст.");
                }
                break;
            case 4:
                puts(stack_is_empty(&stack) ? "Стек пуст." : "Стек не пуст.");
                break;
            case 5:
                stack_print(&stack);
                break;
            case 6:
                stack_clear(&stack);
                puts("Стек очищен.");
                break;
            case 7:
                run_tests();
                break;
            case 0:
                running = false;
                break;
            default:
                puts("Неизвестная команда.");
                break;
        }
    }
    stack_clear(&stack);
    return 0;
}