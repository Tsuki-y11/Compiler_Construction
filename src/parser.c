#include "lexer.h"
#include "parser.h"
#include "ast_gen.h"

char parser_table[42][24][20];
char headings[24][20];

// read one CSV row
int read_csv_row(const char line[], char fields[24][20])
{
	int col = 0;
	int k = 0;

	for (int j = 0; j < 24; j++)
	{
		fields[j][0] = '\0';
	}

	for (int i = 0;; i++)
	{
		char c = line[i];

		if (c == ',' || c == '\n' ||
			c == '\r' || c == '\0')
		{
			if (col >= 24)
			{
				return 0;
			}

			fields[col][k] = '\0';
			col++;
			k = 0;

			if (c != ',')
			{
				break;
			}
		}
		else
		{
			if (col >= 24 || k >= 19)
			{
				return 0;
			}

			fields[col][k++] = c;
		}
	}

	return col == 24;
}

// load parsing table
int load_parser_table()
{
	FILE *fp = fopen("parsing_table.csv", "r");

	if (fp == NULL)
	{
		return 0;
	}

	char line[1000];

	// first header row
	if (fgets(line, sizeof(line), fp) == NULL)
	{
		fclose(fp);
		return 0;
	}

	// second header row
	if (fgets(line, sizeof(line), fp) == NULL ||
		read_csv_row(line, headings) == 0)
	{
		fclose(fp);
		return 0;
	}

	int row = 0;

	while (row < 42 &&
		   fgets(line, sizeof(line), fp) != NULL)
	{
		if (read_csv_row(line, parser_table[row]) == 0)
		{
			fclose(fp);
			return 0;
		}

		int number;

		if (sscanf(parser_table[row][0], "%d", &number) != 1 ||
			number != row)
		{
			fclose(fp);
			return 0;
		}

		row++;
	}

	fclose(fp);

	return row == 42;
}

// find column number
int find_column(const char name[])
{
	for (int i = 0; i < 24; i++)
	{
		int j = 0;

		while (name[j] != '\0' && headings[i][j] != '\0' && name[j] == headings[i][j])
		{
			j++;
		}

		if (name[j] == '\0' && headings[i][j] == '\0')
		{
			return i;
		}
	}

	return -1;
}

int parser_run(Token tokens[], int count)
{
	if (load_parser_table() == 0)
	{
		return -1;
	}

	// grammar rules
	const char *left[17] = {"P0", "Prog", "Prog", "Sent", "Sent", "Sent", "Sent", "E1", "E1", "E2", "E2", "E3", "E3", "E4", "E4", "E4", "E4"};

	int right_size[17] = {1, 2, 1, 7, 7, 5, 4, 3, 1, 3, 1, 3, 1, 1, 1, 1, 3};

	// initialize stacks
	int stk[1000];
	AstNode *node_stk[1000];

	ast_reset();

	int top = 0;
	int pos = 0;

	stk[0] = 0;

	while (1)
	{
		int state = stk[top];

		if (state < 0 || state >= 42)
		{
			return -1;
		}

		const char *lookahead;

		if (pos < count)
		{
			lookahead = tokens[pos].name;
		}
		else
		{
			lookahead = "$";
		}

		// find ACTION
		int col = find_column(lookahead);

		if (col < 1 || col > 16)
		{
			return 0;
		}

		const char *action = parser_table[state][col];

		// Shift
		if (action[0] == 's')
		{
			int next_state;

			if (pos >= count || sscanf(action + 1, "%d", &next_state) != 1 || next_state < 0 || next_state >= 42 || top >= 999)
			{
				return -1;
			}

			// create leaf
			AstNode *leaf = ast_leaf(tokens[pos].name, tokens[pos].value, tokens[pos].type);

			if (leaf == NULL)
			{
				return -1;
			}

			stk[++top] = next_state;
			node_stk[top] = leaf;

			printf("Shift %d\n", next_state);

			pos++;
		}

		// Reduce
		else if (action[0] == 'r')
		{
			int rule;

			if (sscanf(action + 1, "%d", &rule) != 1 || rule < 0 || rule >= 17 || top < right_size[rule])
			{
				return -1;
			}

			printf("Reduce %d\n", rule);

			// get children
			AstNode *children[7];

			for (int i = 0; i < right_size[rule]; i++)
			{
				children[i] = node_stk[top - right_size[rule] + i + 1];
			}

			// create parent node
			AstNode *parent = ast_reduce(rule, left[rule], children, right_size[rule]);

			if (parent == NULL)
			{
				return -1;
			}

			// pop states
			top -= right_size[rule];

			// find GOTO
			int goto_col = find_column(left[rule]);

			if (goto_col < 17 || goto_col > 23)
			{
				return -1;
			}

			int new_state;

			if (sscanf(parser_table[stk[top]][goto_col], "%d", &new_state) != 1 || new_state < 0 || new_state >= 42 || top >= 999)
			{
				return -1;
			}

			// push new state and parent node
			stk[++top] = new_state;
			node_stk[top] = parent;
		}

		// Accept
		else if (action[0] == 'a' && action[1] == 'c' && action[2] == 'c' && action[3] == '\0')
		{
			if (top != 1 ||
				ast_finish(node_stk[top]) == NULL)
			{
				return -1;
			}

			printf("Accept\n");

			return 1;
		}

		// Syntax error
		else
		{
			printf("Syntax error at token %d (%s)\n", pos, lookahead);

			return 0;
		}
	}
}

int parser_test()
{
	printf("Implement parser here.\n");
	return 0;
}