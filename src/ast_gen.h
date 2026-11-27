
typedef struct AstNode
{
    char name[20];
    char value[100];
    char type[20];

    int child_count;
    struct AstNode *children[7];
} AstNode;

void ast_reset();

AstNode *ast_leaf(
    const char name[],
    const char value[],
    const char type[]);

AstNode *ast_reduce(
    int rule,
    const char left[],
    AstNode *children[],
    int count);

AstNode *ast_finish(AstNode *prog);

AstNode *ast_root();

int ast_output(
    const char filename[],
    AstNode *root);

int ast_gen_test();