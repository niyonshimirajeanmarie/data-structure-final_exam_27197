#ifndef MOISTURE_AST_H
#define MOISTURE_AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VAR_NAME 64
#define MAX_VAL_STR  64
#define MAX_ENV_SIZE 32

typedef enum {
    NODE_OPERATOR,
    NODE_IDENTIFIER,
    NODE_NUMBER
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char value[MAX_VAL_STR];
    int num_val;
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

typedef struct {
    char name[MAX_VAR_NAME];
    int value;
} VariableBinding;

typedef struct {
    VariableBinding bindings[MAX_ENV_SIZE];
    int count;
} Environment;

typedef enum {
    AST_SUCCESS = 0,
    AST_ERR_SYNTAX,
    AST_ERR_UNBOUND_VAR,
    AST_ERR_DIV_BY_ZERO,
    AST_ERR_INVALID_OP
} ASTErrorCode;

ASTNode* ast_create_operator(const char *op, ASTNode *left, ASTNode *right);
ASTNode* ast_create_identifier(const char *name);
ASTNode* ast_create_number(int val);
void ast_destroy(ASTNode *root);

ASTNode* ast_build_scenario_tree(void);

ASTNode* ast_parse_expression(const char *expr, char *err_msg, size_t err_size);

void ast_preorder(const ASTNode *root);
void ast_inorder(const ASTNode *root);
void ast_postorder(const ASTNode *root);
void ast_print_visual(const ASTNode *root, int space);

int ast_count_nodes(const ASTNode *root);
int ast_height(const ASTNode *root);

void env_init(Environment *env);
bool env_set(Environment *env, const char *name, int value);
bool env_get(const Environment *env, const char *name, int *out_val);
bool env_parse_string(Environment *env, const char *input, char *err_msg, size_t err_size);
void env_print(const Environment *env);

ASTErrorCode ast_evaluate(const ASTNode *root, const Environment *env, int *out_result, char *unbound_var);

void ast_generate_tac(const ASTNode *root, int *temp_counter);
void ast_generate_bytecode(const ASTNode *root);

void ast_preorder_str(const ASTNode *root, char *buf, size_t size);
void ast_inorder_str(const ASTNode *root, char *buf, size_t size);
void ast_postorder_str(const ASTNode *root, char *buf, size_t size);
void ast_format_tree_str(const ASTNode *root, char *buf, size_t size);
void ast_generate_tac_vm_str(const ASTNode *root, const Environment *env, char *buf, size_t size);

#endif
