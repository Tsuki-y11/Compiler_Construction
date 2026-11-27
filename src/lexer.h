#include <stdio.h>

typedef struct
{
    char name[20];
    char value[100];
    char type[20];
} Token;

int lexer_run(FILE *fp, Token tokens[], int *count);
int compare_lexemes(const char a[], const char b[]);
int lexer_test();