#include <stdio.h>

typedef struct
{
    char name[100];
    char value[100];
    char type[20];
} Symbol;

int duplicate_test(const char a[], const Symbol symbols[], int symbol_count);

int symbol_insert(const char a[], Symbol symbols[], int *symbol_count);

void symbol_print(const Symbol symbols[], int symbol_count);

int symbol_output(const char filename[], const Symbol symbols[], int symbol_count);

int symbol_table_test();