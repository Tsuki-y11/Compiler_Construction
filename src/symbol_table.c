#include "symbol_table.h"

// check whether identifier already exists
int duplicate_test(const char a[], const Symbol symbols[], int symbol_count)
{
	for (int i = 0; i < symbol_count; i++)
	{
		int j = 0;

		while (a[j] != '\0' && symbols[i].name[j] != '\0' && a[j] == symbols[i].name[j])
		{
			j++;
		}

		if (a[j] == '\0' && symbols[i].name[j] == '\0')
		{
			return 1;
		}
	}

	return 0;
}

// insert a new identifier
int symbol_insert(const char a[], Symbol symbols[], int *symbol_count)
{
	// duplicated identifier
	if (duplicate_test(a, symbols, *symbol_count))
	{
		return 0;
	}

	// check capacity
	if (*symbol_count >= 500)
	{
		return -1;
	}

	// save identifier name
	snprintf(symbols[*symbol_count].name, sizeof(symbols[*symbol_count].name), "%s", a);

	// initialize value
	symbols[*symbol_count].value[0] = '\0';

	// initialize type
	snprintf(symbols[*symbol_count].type, sizeof(symbols[*symbol_count].type), "%s", "unknown");

	(*symbol_count)++;

	return 1;
}

// print symbol table for testing
void symbol_print(const Symbol symbols[], int symbol_count)
{
	printf("Total symbols: %d\n", symbol_count);

	for (int i = 0; i < symbol_count; i++)
	{
		printf("[%d] name:%s value:%s type:%s\n", i, symbols[i].name, symbols[i].value, symbols[i].type);
	}
}

// write symbol table into JSON
int symbol_output(const char filename[], const Symbol symbols[], int symbol_count)
{
	FILE *out = fopen(filename, "w");

	if (out == NULL)
	{
		return 0;
	}

	fprintf(out, "[\n");

	for (int i = 0; i < symbol_count; i++)
	{
		fprintf(out, "  {\"name\":\"%s\",\"value\":\"%s\",\"type\":\"%s\"}%s\n", symbols[i].name, symbols[i].value, symbols[i].type, (i == symbol_count - 1) ? "" : ",");
	}

	fprintf(out, "]\n");

	fclose(out);

	return 1;
}

int symbol_table_test()
{
	printf("Symbol table ready.\n");
	return 0;
}