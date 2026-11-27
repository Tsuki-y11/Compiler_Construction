#include <stdio.h>
#include "lexer.h"
#include "symbol_table.h"
#include "parser.h"
#include "ast_gen.h"
#include "type_checker.h"

int lex_output(const char filename[], const Token tokens[], int count)
{
	FILE *out = fopen(filename, "w");
	if (out == NULL)
	{
		return 0;
	}

	fprintf(out, "[\n");
	for (int i = 0; i < count; i++)
	{
		fprintf(out, "  {\"name\":\"%s\",\"value\":\"%s\",\"type\":\"%s\"}%s\n", tokens[i].name, tokens[i].value, tokens[i].type, (i == count - 1) ? "" : ",");
	}
	fprintf(out, "]\n");
	fclose(out);
	return 1;
}

int write_error(const char filename[], const char message[])
{
	FILE *out = fopen(filename, "w");
	if (out == NULL)
	{
		return 0;
	}

	fprintf(out, "%s", message);
	fclose(out);
	return 1;
}

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf("Please provide an input file\n");
		return 1;
	}

	FILE *fp = fopen(argv[1], "r");
	if (fp == NULL)
	{
		printf("Error in opening the file %s\n", argv[1]);
		return 1;
	}

	printf("The input file is %s\n", argv[1]);

	char lex_file[512];
	char parse_file[512];
	char type_file[512];
	char symbol_file[512];

	if (snprintf(lex_file, sizeof(lex_file), "%s_lex.json", argv[1]) >= (int)sizeof(lex_file) ||
		snprintf(parse_file, sizeof(parse_file), "%s_parse.json", argv[1]) >= (int)sizeof(parse_file) ||
		snprintf(type_file, sizeof(type_file), "%s_type.json", argv[1]) >= (int)sizeof(type_file) ||
		snprintf(symbol_file, sizeof(symbol_file), "%s_symbol.json", argv[1]) >= (int)sizeof(symbol_file))
	{
		printf("Input file name too long\n");
		fclose(fp);
		return 1;
	}

	Token tokens[500];
	Symbol symbols[500];
	int count = 0;
	int symbol_count = 0;

	// Phase 1: lexical analysis
	int result = lexer_run(fp, tokens, &count);
	fclose(fp);

	if (result == 0)
	{
		printf("Lexical error\n");
		int ok = 1;
		if (!write_error(lex_file, "Lexical error"))
			ok = 0;
		if (!write_error(parse_file, "Lexical error"))
			ok = 0;
		if (!write_error(type_file, "Lexical error"))
			ok = 0;
		if (!write_error(symbol_file, "Lexical error"))
			ok = 0;
		if (!ok)
			printf("Cannot write error files\n");
		return 1;
	}

	if (!lex_output(lex_file, tokens, count))
	{
		printf("Cannot create lex JSON file\n");
		return 1;
	}

	// initial symbol table
	for (int i = 0; i < count; i++)
	{
		if (compare_lexemes(tokens[i].name, "id"))
		{
			int answer = symbol_insert(tokens[i].value, symbols, &symbol_count);
			if (answer == -1)
			{
				printf("Too many symbols\n");
				return 1;
			}
		}
	}

	if (!symbol_output(symbol_file, symbols, symbol_count))
	{
		printf("Cannot create symbol JSON file\n");
		return 1;
	}

	// SLR syntax analysis
	int parse_result = parser_run(tokens, count);

	if (parse_result == -1)
	{
		printf("Cannot load or use parsing table\n");
		return 1;
	}

	if (parse_result == 0)
	{
		printf("Syntax error\n");
		if (!write_error(parse_file, "Syntax error") || !write_error(type_file, "Syntax error"))
		{
			printf("Cannot write syntax error files\n");
		}
		return 1;
	}

	printf("Parsing successful\n");

	// Save the syntax tree before type checking modifies the node types.
	if (!ast_output(parse_file, ast_root()))
	{
		printf("Cannot create parse JSON file\n");
		return 1;
	}

	// type checking modifies the same tree after parse JSON was saved.
	int type_result = type_checker_run(ast_root(), symbols, symbol_count);
	if (type_result == -1)
	{
		printf("Cannot check types\n");
		return 1;
	}

	if (!ast_output(type_file, ast_root()))
	{
		printf("Cannot create type JSON file\n");
		return 1;
	}

	if (!symbol_output(symbol_file, symbols, symbol_count))
	{
		printf("Cannot update symbol JSON file\n");
		return 1;
	}

	if (type_result == 0)
	{
		printf("Type error\n");
	}
	else
	{
		printf("Type checking successful\n");
	}

	printf("Total tokens: %d\n", count);
	for (int i = 0; i < count; i++)
	{
		printf("[%d] name:%s value:%s type:%s\n", i, tokens[i].name, tokens[i].value, tokens[i].type);
	}
	symbol_print(symbols, symbol_count);
	return 0;
}
