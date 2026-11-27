#include "lexer.h"

int numbers_test(const char a[]);
int identifier_test(const char a[]);
int classify_lexeme(const char a[], Token tokens[], int *count);

int lexer_run(FILE *fp, Token tokens[], int *count)
{
	int cha;
	char nums[100];
	int len = 0;
	int old_type = 0;
	int new_type = 0;

	while ((cha = fgetc(fp)) != EOF)
	{
		if (cha == ' ' || cha == '\t' || cha == '\n' || cha == '\r')
		{
			if (len > 0)
			{
				nums[len] = '\0';

				if (classify_lexeme(nums, tokens, count) == 0)
				{
					return 0;
				}

				len = 0;
				old_type = 0;
			}
		}
		else
		{
			if (cha >= 'a' && cha <= 'z')
			{
				new_type = 1;
			}
			else if (cha >= '0' && cha <= '9')
			{
				new_type = 2;
			}
			else
			{
				new_type = 3;
			}

			// A new lexeme starts when the character category changes.
			if (len > 0 && (new_type != old_type || new_type == 3 || (new_type == 2 && nums[0] == '0')))
			{
				nums[len] = '\0';

				if (classify_lexeme(nums, tokens, count) == 0)
				{
					return 0;
				}

				len = 0;
			}

			if (len >= 99)
			{
				return 0;
			}

			nums[len++] = (char)cha;
			old_type = new_type;

			// Operators and punctuation are individual lexemes.
			if (new_type == 3)
			{
				nums[len] = '\0';

				if (classify_lexeme(nums, tokens, count) == 0)
				{
					return 0;
				}

				len = 0;
				old_type = 0;
			}
		}
	}

	// last lexeme
	if (len > 0)
	{
		nums[len] = '\0';

		if (classify_lexeme(nums, tokens, count) == 0)
		{
			return 0;
		}
	}

	if (*count == 0)
	{
		return 0;
	}

	return 1;
}

int classify_lexeme(const char a[], Token tokens[], int *count)
{
	char na_keywords[11][10] = {"if", "while", "xor", "+", ">", "=", ";", "{", "}", "(", ")"};
	char texp_keywords[2][10] = {"int", "bool"};
	char blit_keywords[2][10] = {"true", "false"};

	if (*count >= 500)
	{
		return 0;
	}

	// NA tokens
	for (int i = 0; i < 11; i++)
	{
		if (compare_lexemes(a, na_keywords[i]))
		{
			snprintf(tokens[*count].name, sizeof(tokens[*count].name), "%s", a);

			tokens[*count].value[0] = '\0';

			snprintf(tokens[*count].type, sizeof(tokens[*count].type), "%s", "NA");

			(*count)++;
			return 1;
		}
	}

	// texp tokens
	for (int i = 0; i < 2; i++)
	{
		if (compare_lexemes(a, texp_keywords[i]))
		{
			snprintf(tokens[*count].name, sizeof(tokens[*count].name), "%s", "texp");

			snprintf(tokens[*count].value, sizeof(tokens[*count].value), "%s", a);

			snprintf(tokens[*count].type, sizeof(tokens[*count].type), "%s", "texp");

			(*count)++;
			return 1;
		}
	}

	// blit tokens
	for (int i = 0; i < 2; i++)
	{
		if (compare_lexemes(a, blit_keywords[i]))
		{
			snprintf(tokens[*count].name, sizeof(tokens[*count].name), "%s", "blit");

			snprintf(tokens[*count].value, sizeof(tokens[*count].value), "%s", a);

			snprintf(tokens[*count].type, sizeof(tokens[*count].type), "%s", "bool");

			(*count)++;
			return 1;
		}
	}

	// ilit tokens
	if (numbers_test(a))
	{
		snprintf(tokens[*count].name, sizeof(tokens[*count].name), "%s", "ilit");

		snprintf(tokens[*count].value, sizeof(tokens[*count].value), "%s", a);

		snprintf(tokens[*count].type, sizeof(tokens[*count].type), "%s", "int");

		(*count)++;
		return 1;
	}

	// identifier tokens
	else if (identifier_test(a))
	{
		snprintf(tokens[*count].name, sizeof(tokens[*count].name), "%s", "id");

		snprintf(tokens[*count].value, sizeof(tokens[*count].value), "%s", a);

		snprintf(tokens[*count].type, sizeof(tokens[*count].type), "%s", "unknown");

		(*count)++;
		return 1;
	}

	else
	{
		return 0;
	}
}

int compare_lexemes(const char a[], const char b[])
{
	if (a[0] == '\0' && b[0] == '\0')
	{
		return 1;
	}

	int i = 0;

	while (a[i] != '\0' && b[i] != '\0')
	{
		if (a[i] != b[i])
		{
			return 0;
		}

		i++;
	}

	if (a[i] == '\0' && b[i] == '\0')
	{
		return 1;
	}

	return 0;
}

int numbers_test(const char a[])
{
	if (a[0] == '\0')
	{
		return 0;
	}

	int i = 0;

	while (a[i] != '\0')
	{
		// if only has one character
		if (i == 0 && a[i + 1] == '\0')
		{
			if (a[i] >= '0' && a[i] <= '9')
			{
				return 1;
			}
			else
			{
				return 0;
			}
		}
		else
		{
			if (i == 0)
			{
				if (a[i] < '1' || a[i] > '9')
				{
					return 0;
				}
			}
			else
			{
				if (a[i] < '0' || a[i] > '9')
				{
					return 0;
				}
			}
		}

		i++;
	}

	return 1;
}

int identifier_test(const char a[])
{
	if (a[0] == '\0')
	{
		return 0;
	}

	int i = 0;

	while (a[i] != '\0')
	{
		if (a[i] < 'a' || a[i] > 'z')
		{
			return 0;
		}

		i++;
	}

	// cannot be keywords
	if (compare_lexemes(a, "int") || compare_lexemes(a, "bool") || compare_lexemes(a, "true") || compare_lexemes(a, "false") || compare_lexemes(a, "if") || compare_lexemes(a, "while") || compare_lexemes(a, "xor"))
	{
		return 0;
	}

	return 1;
}

int lexer_test()
{
	printf("Implement lexer here.\n");
	return 0;
}