/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 1: Moisture Rule Compiler (Binary Tree Abstract Syntax Tree - AST)
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 * Header: Definitions, Data Structures, and API declarations for AST Compiler
 */

#ifndef MOISTURE_AST_H
#define MOISTURE_AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VAR_NAME 64
#define MAX_VAL_STR  64
#define MAX_ENV_SIZE 32

/* Node types in the Binary AST */
typedef enum {
    NODE_OPERATOR,    /* Logical / Relational operator (&&, ||, !, <, ==, etc.) */
    NODE_IDENTIFIER,  /* Variable name (moisture, dry_soil, soil_wet, etc.) */
    NODE_NUMBER       /* Literal numeric constant (35, 1, 0, etc.) */
} NodeType;

/* Binary Expression Tree Node structure */
typedef struct ASTNode {
    NodeType type;
    char value[MAX_VAL_STR];
    int num_val;               /* Populated if type == NODE_NUMBER */
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

/* Environment mapping: identifier -> integer value */
typedef struct {
    char name[MAX_VAR_NAME];
    int value;
} VariableBinding;

typedef struct {
    VariableBinding bindings[MAX_ENV_SIZE];
    int count;
} Environment;

/* Error codes */
typedef enum {
    AST_SUCCESS = 0,
    AST_ERR_SYNTAX,
    AST_ERR_UNBOUND_VAR,
    AST_ERR_DIV_BY_ZERO,
    AST_ERR_INVALID_OP
} ASTErrorCode;

/* AST Node Constructors & Destructors */
ASTNode* ast_create_operator(const char *op, ASTNode *left, ASTNode *right);
ASTNode* ast_create_identifier(const char *name);
ASTNode* ast_create_number(int val);
void ast_destroy(ASTNode *root);

/* Scenario Construction: (moisture < 35 || dry_soil == 1) && !soil_wet */
ASTNode* ast_build_scenario_tree(void);

/* Recursive Descent Parser for dynamic expressions */
ASTNode* ast_parse_expression(const char *expr, char *err_msg, size_t err_size);

/* Traversals */
void ast_preorder(const ASTNode *root);
void ast_inorder(const ASTNode *root);
void ast_postorder(const ASTNode *root);
void ast_print_visual(const ASTNode *root, int space);

/* Tree Metrics */
int ast_count_nodes(const ASTNode *root);
int ast_height(const ASTNode *root);

/* Environment Operations */
void env_init(Environment *env);
bool env_set(Environment *env, const char *name, int value);
bool env_get(const Environment *env, const char *name, int *out_val);
bool env_parse_string(Environment *env, const char *input, char *err_msg, size_t err_size);
void env_print(const Environment *env);

/* AST Evaluation */
ASTErrorCode ast_evaluate(const ASTNode *root, const Environment *env, int *out_result, char *unbound_var);

/* Intermediate Code Generation (Three-Address Code & Bytecode) */
void ast_generate_tac(const ASTNode *root, int *temp_counter);
void ast_generate_bytecode(const ASTNode *root);

/* String-buffered formatting helpers (shared by CLI & Win32 GUI) */
void ast_preorder_str(const ASTNode *root, char *buf, size_t size);
void ast_inorder_str(const ASTNode *root, char *buf, size_t size);
void ast_postorder_str(const ASTNode *root, char *buf, size_t size);
void ast_format_tree_str(const ASTNode *root, char *buf, size_t size);
void ast_generate_tac_vm_str(const ASTNode *root, const Environment *env, char *buf, size_t size);

#endif /* MOISTURE_AST_H */
