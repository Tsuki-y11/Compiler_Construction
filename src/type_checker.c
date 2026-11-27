#include <stdio.h>
#include "ast_gen.h"
#include "symbol_table.h"
#include "type_checker.h"

// Compare two words without using extra libraries.
int same_word(const char a[], const char b[])
{
	int i = 0;
	while (a[i] != '\0' && b[i] != '\0')
	{
		if (a[i] != b[i])
		{
			return 0;
		}
		i++;
	}
	return a[i] == '\0' && b[i] == '\0';
}

// Find an identifier in the symbol table.
Symbol *find_symbol(const char name[], Symbol symbols[], int symbol_count)
{
	for (int i = 0; i < symbol_count; i++)
	{
		if (same_word(name, symbols[i].name))
		{
			return &symbols[i];
		}
	}
	return NULL;
}

void set_node_type(AstNode *node, const char type[])
{
	snprintf(node->type, sizeof(node->type), "%s", type);
}

// Check the tree in program order, so declarations come before later uses.
const char *check_node(AstNode *node, Symbol symbols[], int symbol_count)
{
	if (node == NULL)
	{
		return "error";
	}

	// An identifier obtains its current declared type.
	if (same_word(node->name, "id"))
	{
		Symbol *found = find_symbol(node->value, symbols, symbol_count);
		if (found == NULL || same_word(found->type, "unknown"))
		{
			set_node_type(node, "error");
		}
		else
		{
			set_node_type(node, found->type);
		}
		return node->type;
	}

	// Leaf tokens other than identifiers keep their original types.
	if (node->child_count == 0)
	{
		return node->type;
	}

	// Declaration, assignment, if and while.
	if (same_word(node->name, "Sent"))
	{
		// texp id = E1 ;
		if (node->child_count == 5 && same_word(node->children[0]->name, "texp"))
		{
			AstNode *id = node->children[1];
			const char *wanted = node->children[0]->value;
			const char *actual = check_node(node->children[3], symbols, symbol_count);
			Symbol *entry = find_symbol(id->value, symbols, symbol_count);

			if (same_word(wanted, actual))
			{
				set_node_type(id, wanted);
				set_node_type(node, "NA");
			}
			else
			{
				set_node_type(id, "error");
				set_node_type(node, "error");
			}

			if (entry != NULL)
			{
				snprintf(entry->type, sizeof(entry->type), "%s", id->type);
			}
			return node->type;
		}

		// id = E1 ;
		if (node->child_count == 4)
		{
			const char *wanted = check_node(node->children[0], symbols, symbol_count);
			const char *actual = check_node(node->children[2], symbols, symbol_count);
			if (same_word(wanted, actual) && !same_word(wanted, "error"))
			{
				set_node_type(node, "NA");
			}
			else
			{
				set_node_type(node, "error");
			}
			return node->type;
		}

		// while ( E1 ) { Prog }  or  if ( E1 ) { Prog }
		if (node->child_count == 7)
		{
			const char *guard = check_node(node->children[2], symbols, symbol_count);
			int guard_ok = same_word(guard, "bool");
			const char *body = check_node(node->children[5], symbols, symbol_count);

			if (guard_ok && same_word(body, "NA"))
			{
				set_node_type(node, "NA");
			}
			else
			{
				set_node_type(node, "error");
			}
			return node->type;
		}
		set_node_type(node, "error");
		return node->type;
	}

	// One or multiple statements, left to right.
	if (same_word(node->name, "Prog"))
	{
		if (node->child_count == 1)
		{
			const char *result = check_node(node->children[0], symbols, symbol_count);
			set_node_type(node, result);
			return node->type;
		}
		if (node->child_count == 2)
		{
			const char *first = check_node(node->children[0], symbols, symbol_count);
			int first_ok = same_word(first, "NA");
			const char *second = check_node(node->children[1], symbols, symbol_count);
			if (first_ok && same_word(second, "NA"))
			{
				set_node_type(node, "NA");
			}
			else
			{
				set_node_type(node, "error");
			}
			return node->type;
		}
		set_node_type(node, "error");
		return node->type;
	}

	// P0 -> Prog
	if (same_word(node->name, "P0"))
	{
		const char *result = check_node(node->children[0], symbols, symbol_count);
		set_node_type(node, result);
		return node->type;
	}

	// Expression nodes: E1, E2, E3, E4.
	if (same_word(node->name, "E1") || same_word(node->name, "E2") || same_word(node->name, "E3") || same_word(node->name, "E4"))
	{
		if (node->child_count == 1)
		{
			const char *result = check_node(node->children[0], symbols, symbol_count);
			set_node_type(node, result);
			return node->type;
		}
		if (node->child_count == 3)
		{
			if (same_word(node->name, "E4"))
			{
				const char *result = check_node(node->children[1], symbols, symbol_count);
				set_node_type(node, result);
				return node->type;
			}
			const char *a = check_node(node->children[0], symbols, symbol_count);
			int left_int = same_word(a, "int");
			int left_bool = same_word(a, "bool");
			const char *b = check_node(node->children[2], symbols, symbol_count);
			int right_int = same_word(b, "int");
			int right_bool = same_word(b, "bool");

			if (same_word(node->name, "E3") && left_int && right_int)
			{
				set_node_type(node, "int");
			}
			else if (same_word(node->name, "E2") && left_int && right_int)
			{
				set_node_type(node, "bool");
			}
			else if (same_word(node->name, "E1") && left_bool && right_bool)
			{
				set_node_type(node, "bool");
			}
			else
			{
				set_node_type(node, "error");
			}
			return node->type;
		}
	}

	set_node_type(node, "error");
	return node->type;
}

int type_checker_run(AstNode *root, Symbol symbols[], int symbol_count)
{
	if (root == NULL)
	{
		return -1;
	}
	const char *type = check_node(root, symbols, symbol_count);

	// Undeclared identifiers have type error after type checking.
	for (int i = 0; i < symbol_count; i++)
	{
		if (same_word(symbols[i].type, "unknown"))
		{
			snprintf(symbols[i].type, sizeof(symbols[i].type), "%s", "error");
		}
	}

	return same_word(type, "error") ? 0 : 1;
}

int type_checker_test()
{
	printf("Type checker ready.\n");
	return 0;
}