#include "include/libasm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdint.h>

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

static int tests_passed = 0;
static int tests_failed = 0;

static void check(const char *name, int condition)
{
    if (condition)
    {
        printf(GREEN "[PASS] %s\n" RESET, name);
        tests_passed++;
    }
    else
    {
        printf(RED "[FAIL] %s\n" RESET, name);
        tests_failed++;
    }
}

static void test_strlen(void)
{
    check("strlen normal",
        ft_strlen("Hello") == strlen("Hello"));

    check("strlen empty",
        ft_strlen("") == 0);

    check("strlen long",
        ft_strlen("Assembly is interesting") ==
        strlen("Assembly is interesting"));
}

static void test_strcpy(void)
{
    char dest1[50];
    char dest2[50];

    char *result1 = ft_strcpy(dest1, "Hello");
    char *result2 = strcpy(dest2, "Hello");

    check("strcpy content",
        strcmp(dest1, dest2) == 0);

    check("strcpy return value",
        result1 == dest1 && result2 == dest2);

    char empty[10];
    ft_strcpy(empty, "");

    check("strcpy empty",
        strcmp(empty, "") == 0);
}

static void test_strcmp(void)
{
    check("strcmp identical",
        ft_strcmp("Hello", "Hello") == 0);

    check("strcmp first smaller",
        ft_strcmp("abc", "abd") < 0);

    check("strcmp first greater",
        ft_strcmp("abd", "abc") > 0);

    check("strcmp empty",
        ft_strcmp("", "") == 0);

    check("strcmp unsigned bytes",
        ft_strcmp("\200", "\177") > 0);
}

static void test_write(void)
{
    const char message[] = "Testing ft_write\n";

    ssize_t result = ft_write(
        STDOUT_FILENO,
        message,
        sizeof(message) - 1
    );

    check("write valid descriptor",
        result == (ssize_t)(sizeof(message) - 1));

    errno = 0;
    result = ft_write(-1, message, sizeof(message) - 1);

    check("write invalid descriptor",
        result == -1 && errno == EBADF);
}

static void test_read(void)
{
    int pipefd[2];
    char buffer[20] = {0};

    if (pipe(pipefd) == -1)
    {
        check("read pipe setup", 0);
        return;
    }

    write(pipefd[1], "Hello", 5);
    close(pipefd[1]);

    ssize_t result = ft_read(pipefd[0], buffer, sizeof(buffer));
    close(pipefd[0]);

    check("read valid descriptor",
        result == 5 && strcmp(buffer, "Hello") == 0);

    errno = 0;
    result = ft_read(-1, buffer, sizeof(buffer));

    check("read invalid descriptor",
        result == -1 && errno == EBADF);
}

static void test_strdup(void)
{
    char *copy = ft_strdup("Hello Assembly");

    check("strdup content",
        copy != NULL && strcmp(copy, "Hello Assembly") == 0);

    check("strdup independent memory",
        copy != NULL && copy != (char *)"Hello Assembly");

    free(copy);

    copy = ft_strdup("");

    check("strdup empty",
        copy != NULL && strcmp(copy, "") == 0);

    free(copy);
}

static void test_calloc(void)
{
    size_t count = 5;

    int *array = ft_calloc(count, sizeof(int));

    int all_zero = (array != NULL);

    if (array)
    {
        for (size_t i = 0; i < count; i++)
        {
            if (array[i] != 0)
                all_zero = 0;
        }
    }

    check("calloc zero initialization", all_zero);
    free(array);

    errno = 0;

    void *overflow = ft_calloc(SIZE_MAX, 2);

    check("calloc overflow",
        overflow == NULL && errno == ENOMEM);
}

int main(void)
{
    printf("\n===== LIBASM TESTS =====\n\n");

    test_strlen();
    test_strcpy();
    test_strcmp();
    test_write();
    test_read();
    test_strdup();
    test_calloc();

    printf("\n===== RESULTS =====\n");
    printf(GREEN "Passed: %d\n" RESET, tests_passed);
    printf(RED "Failed: %d\n" RESET, tests_failed);

    return (tests_failed != 0);
}