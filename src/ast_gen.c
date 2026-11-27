#include <stdio.h>
#include "ast_gen.h"

// save all tree nodes
static AstNode nodes[6000];
static int used = 0;
static AstNode *root = NULL;

void ast_reset()
{
	used = 0;
	root = NULL;
}

// create a leaf or a basic node
AstNode *ast_leaf(
	const char name[],
	const char value[],
	const char type[])
{
	if (used >= 6000)
	{
		return NULL;
	}

	AstNode *node = &nodes[used];
	used++;

	snprintf(node->name, sizeof(node->name), "%s", name);

	snprintf(node->value, sizeof(node->value), "%s", value);

	snprintf(node->type, sizeof(node->type), "%s", type);

	node->child_count = 0;

	return node;
}

// create parent node when parser reduces
AstNode *ast_reduce(
	int rule,
	const char left[],
	AstNode *children[],
	int count)
{
	AstNode *node = ast_leaf(left, "", "unknown");

	if (node == NULL)
	{
		return NULL;
	}

	if (count > 7)
	{
		return NULL;
	}

	node->child_count = count;

	for (int i = 0; i < count; i++)
	{
		node->children[i] = children[i];
	}

	return node;
}

// create P0 after Accept
AstNode *ast_finish(AstNode *prog)
{
	if (prog == NULL)
	{
		return NULL;
	}

	root = ast_leaf("P0", "", "unknown");

	if (root == NULL)
	{
		return NULL;
	}

	root->child_count = 1;
	root->children[0] = prog;

	return root;
}

AstNode *ast_root()
{
	return root;
}

// print one node and its children
void ast_print(FILE *out, AstNode *node)
{
	fprintf(out,
			"{\"name\":\"%s\",\"value\":\"%s\",\"type\":\"%s\"", node->name, node->value, node->type);

	if (node->child_count > 0)
	{
		fprintf(out, ",\"children\":[");

		for (int i = 0; i < node->child_count; i++)
		{
			if (i > 0)
			{
				fprintf(out, ",");
			}

			ast_print(out, node->children[i]);
		}

		fprintf(out, "]");
	}

	fprintf(out, "}");
}

// write the tree into JSON
int ast_output(
	const char filename[],
	AstNode *root)
{
	if (root == NULL)
	{
		return 0;
	}

	FILE *out = fopen(filename, "w");

	if (out == NULL)
	{
		return 0;
	}

	ast_print(out, root);

	fprintf(out, "\n");
	fclose(out);

	return 1;
}

int ast_gen_test()
{
	printf("AST functions ready.\n");
	return 0;
}