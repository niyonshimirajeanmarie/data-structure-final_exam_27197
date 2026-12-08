/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 1: Moisture Rule Compiler (Binary Tree AST)
 * Implementation of AST, Parser, Traversals, Evaluator, and Code Generator
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 */

#include "moisture_ast.h"
#include <ctype.h>

#define COUNT_SPACE 6

/* -------------------------------------------------------------------------
 * AST Node Allocation & Destruction
 * ------------------------------------------------------------------------- */
ASTNode* ast_create_operator(const char *op, ASTNode *left, ASTNode *right) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "[Fatal Error] Out of memory allocating AST operator node.\n");
        exit(EXIT_FAILURE);
    }
    node->type = NODE_OPERATOR;
    strncpy(node->value, op, MAX_VAL_STR - 1);
    node->value[MAX_VAL_STR - 1] = '\0';
    node->num_val = 0;
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* ast_create_identifier(const char *name) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "[Fatal Error] Out of memory allocating AST identifier node.\n");
        exit(EXIT_FAILURE);
    }
    node->type = NODE_IDENTIFIER;
    strncpy(node->value, name, MAX_VAL_STR - 1);
    node->value[MAX_VAL_STR - 1] = '\0';
    node->num_val = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

ASTNode* ast_create_number(int val) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "[Fatal Error] Out of memory allocating AST number node.\n");
        exit(EXIT_FAILURE);
    }
    node->type = NODE_NUMBER;
    snprintf(node->value, MAX_VAL_STR, "%d", val);
    node->num_val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void ast_destroy(ASTNode *root) {
    if (!root) return;
    ast_destroy(root->left);
    ast_destroy(root->right);
    free(root);
}

/* -------------------------------------------------------------------------
 * Scenario AST Construction
 * Rule: (moisture < 35 || dry_soil == 1) && !soil_wet
 * ------------------------------------------------------------------------- */
ASTNode* ast_build_scenario_tree(void) {
    /* Subtree 1: moisture < 35 */
    ASTNode *n_moisture = ast_create_identifier("moisture");
    ASTNode *n_35 = ast_create_number(35);
    ASTNode *n_lt = ast_create_operator("<", n_moisture, n_35);

    /* Subtree 2: dry_soil == 1 */
    ASTNode *n_dry = ast_create_identifier("dry_soil");
    ASTNode *n_1 = ast_create_number(1);
    ASTNode *n_eq = ast_create_operator("==", n_dry, n_1);

    /* Disjunction: (moisture < 35 || dry_soil == 1) */
    ASTNode *n_or = ast_create_operator("||", n_lt, n_eq);

    /* Unary NOT: !soil_wet */
    ASTNode *n_soil_wet = ast_create_identifier("soil_wet");
    ASTNode *n_not = ast_create_operator("!", n_soil_wet, NULL);

    /* Root Conjunction: (left) && (right) */
    ASTNode *root = ast_create_operator("&&", n_or, n_not);

    return root;
}

/* -------------------------------------------------------------------------
 * Recursive Descent Lexer & Parser
 * Grammar:
 *   Expr       := OrExpr
 *   OrExpr     := AndExpr ( '||' AndExpr )*
 *   AndExpr    := EqExpr ( '&&' EqExpr )*
 *   EqExpr     := RelExpr ( ('==' | '!=') RelExpr )*
 *   RelExpr    := UnaryExpr ( ('<' | '<=' | '>' | '>=') UnaryExpr )*
 *   UnaryExpr  := '!' UnaryExpr | Primary
 *   Primary    := NUMBER | IDENTIFIER | '(' Expr ')'
 * ------------------------------------------------------------------------- */

typedef enum {
    TOK_EOF,
    TOK_NUM,
    TOK_IDENT,
    TOK_OR,       /* || */
    TOK_AND,      /* && */
    TOK_EQ,       /* == */
    TOK_NEQ,      /* != */
    TOK_LT,       /* <  */
    TOK_LTE,      /* <= */
    TOK_GT,       /* >  */
    TOK_GTE,      /* >= */
    TOK_NOT,      /* !  */
    TOK_LPAREN,   /* (  */
    TOK_RPAREN,   /* )  */
    TOK_UNKNOWN
} TokenKind;

typedef struct {
    TokenKind kind;
    char text[64];
    int int_val;
    int pos;
} Token;

typedef struct {
    const char *src;
    int cursor;
    Token current;
    char *err_buf;
    size_t err_size;
    bool has_error;
} Parser;

static void parser_next_token(Parser *p);

static void parser_set_error(Parser *p, const char *msg) {
    if (!p->has_error) {
        p->has_error = true;
        snprintf(p->err_buf, p->err_size, "Syntax error at column %d: %s (near '%s')",
                 p->current.pos + 1, msg, p->current.text);
    }
}

static void parser_skip_whitespace(Parser *p) {
    while (p->src[p->cursor] && isspace((unsigned char)p->src[p->cursor])) {
        p->cursor++;
    }
}

static void parser_next_token(Parser *p) {
    parser_skip_whitespace(p);
    p->current.pos = p->cursor;

    char c = p->src[p->cursor];
    if (c == '\0') {
        p->current.kind = TOK_EOF;
        strcpy(p->current.text, "<EOF>");
        return;
    }

    /* Single or double char operators */
    if (c == '|' && p->src[p->cursor + 1] == '|') {
        p->current.kind = TOK_OR;
        strcpy(p->current.text, "||");
        p->cursor += 2;
        return;
    }
    if (c == '&' && p->src[p->cursor + 1] == '&') {
        p->current.kind = TOK_AND;
        strcpy(p->current.text, "&&");
        p->cursor += 2;
        return;
    }
    if (c == '=' && p->src[p->cursor + 1] == '=') {
        p->current.kind = TOK_EQ;
        strcpy(p->current.text, "==");
        p->cursor += 2;
        return;
    }
    if (c == '!' && p->src[p->cursor + 1] == '=') {
        p->current.kind = TOK_NEQ;
        strcpy(p->current.text, "!=");
        p->cursor += 2;
        return;
    }
    if (c == '<' && p->src[p->cursor + 1] == '=') {
        p->current.kind = TOK_LTE;
        strcpy(p->current.text, "<=");
        p->cursor += 2;
        return;
    }
    if (c == '>' && p->src[p->cursor + 1] == '=') {
        p->current.kind = TOK_GTE;
        strcpy(p->current.text, ">=");
        p->cursor += 2;
        return;
    }
    if (c == '<') {
        p->current.kind = TOK_LT;
        strcpy(p->current.text, "<");
        p->cursor++;
        return;
    }
    if (c == '>') {
        p->current.kind = TOK_GT;
        strcpy(p->current.text, ">");
        p->cursor++;
        return;
    }
    if (c == '!') {
        p->current.kind = TOK_NOT;
        strcpy(p->current.text, "!");
        p->cursor++;
        return;
    }
    if (c == '(') {
        p->current.kind = TOK_LPAREN;
        strcpy(p->current.text, "(");
        p->cursor++;
        return;
    }
    if (c == ')') {
        p->current.kind = TOK_RPAREN;
        strcpy(p->current.text, ")");
        p->cursor++;
        return;
    }

    /* Numbers */
    if (isdigit((unsigned char)c)) {
        int start = p->cursor;
        while (isdigit((unsigned char)p->src[p->cursor])) {
            p->cursor++;
        }
        int len = p->cursor - start;
        if (len >= (int)sizeof(p->current.text)) len = sizeof(p->current.text) - 1;
        strncpy(p->current.text, p->src + start, len);
        p->current.text[len] = '\0';
        p->current.int_val = atoi(p->current.text);
        p->current.kind = TOK_NUM;
        return;
    }

    /* Identifiers: [a-zA-Z_][a-zA-Z0-9_]* */
    if (isalpha((unsigned char)c) || c == '_') {
        int start = p->cursor;
        while (isalnum((unsigned char)p->src[p->cursor]) || p->src[p->cursor] == '_') {
            p->cursor++;
        }
        int len = p->cursor - start;
        if (len >= (int)sizeof(p->current.text)) len = sizeof(p->current.text) - 1;
        strncpy(p->current.text, p->src + start, len);
        p->current.text[len] = '\0';
        p->current.kind = TOK_IDENT;
        return;
    }

    /* Unknown symbol */
    p->current.kind = TOK_UNKNOWN;
    snprintf(p->current.text, sizeof(p->current.text), "%c", c);
    p->cursor++;
}

/* Forward declarations */
static ASTNode* parse_or(Parser *p);
static ASTNode* parse_and(Parser *p);
static ASTNode* parse_eq(Parser *p);
static ASTNode* parse_rel(Parser *p);
static ASTNode* parse_unary(Parser *p);
static ASTNode* parse_primary(Parser *p);

static ASTNode* parse_primary(Parser *p) {
    if (p->has_error) return NULL;

    if (p->current.kind == TOK_NUM) {
        ASTNode *node = ast_create_number(p->current.int_val);
        parser_next_token(p);
        return node;
    }
    if (p->current.kind == TOK_IDENT) {
        ASTNode *node = ast_create_identifier(p->current.text);
        parser_next_token(p);
        return node;
    }
    if (p->current.kind == TOK_LPAREN) {
        parser_next_token(p);
        ASTNode *node = parse_or(p);
        if (p->has_error) return node;

        if (p->current.kind != TOK_RPAREN) {
            parser_set_error(p, "Missing closing parenthesis ')'");
            ast_destroy(node);
            return NULL;
        }
        parser_next_token(p);
        return node;
    }

    parser_set_error(p, "Expected identifier, number, or '('");
    return NULL;
}

static ASTNode* parse_unary(Parser *p) {
    if (p->has_error) return NULL;

    if (p->current.kind == TOK_NOT) {
        parser_next_token(p);
        ASTNode *child = parse_unary(p);
        if (p->has_error) {
            ast_destroy(child);
            return NULL;
        }
        return ast_create_operator("!", child, NULL);
    }
    return parse_primary(p);
}

static ASTNode* parse_rel(Parser *p) {
    ASTNode *left = parse_unary(p);
    while (!p->has_error && (p->current.kind == TOK_LT  || p->current.kind == TOK_LTE ||
                             p->current.kind == TOK_GT  || p->current.kind == TOK_GTE)) {
        char op[8];
        strcpy(op, p->current.text);
        parser_next_token(p);
        ASTNode *right = parse_unary(p);
        if (p->has_error) {
            ast_destroy(left);
            ast_destroy(right);
            return NULL;
        }
        left = ast_create_operator(op, left, right);
    }
    return left;
}

static ASTNode* parse_eq(Parser *p) {
    ASTNode *left = parse_rel(p);
    while (!p->has_error && (p->current.kind == TOK_EQ || p->current.kind == TOK_NEQ)) {
        char op[8];
        strcpy(op, p->current.text);
        parser_next_token(p);
        ASTNode *right = parse_rel(p);
        if (p->has_error) {
            ast_destroy(left);
            ast_destroy(right);
            return NULL;
        }
        left = ast_create_operator(op, left, right);
    }
    return left;
}

static ASTNode* parse_and(Parser *p) {
    ASTNode *left = parse_eq(p);
    while (!p->has_error && p->current.kind == TOK_AND) {
        parser_next_token(p);
        ASTNode *right = parse_eq(p);
        if (p->has_error) {
            ast_destroy(left);
            ast_destroy(right);
            return NULL;
        }
        left = ast_create_operator("&&", left, right);
    }
    return left;
}

static ASTNode* parse_or(Parser *p) {
    ASTNode *left = parse_and(p);
    while (!p->has_error && p->current.kind == TOK_OR) {
        parser_next_token(p);
        ASTNode *right = parse_and(p);
        if (p->has_error) {
            ast_destroy(left);
            ast_destroy(right);
            return NULL;
        }
        left = ast_create_operator("||", left, right);
    }
    return left;
}

ASTNode* ast_parse_expression(const char *expr, char *err_msg, size_t err_size) {
    Parser p;
    p.src = expr;
    p.cursor = 0;
    p.err_buf = err_msg;
    p.err_size = err_size;
    p.has_error = false;
    err_msg[0] = '\0';

    parser_next_token(&p);
    ASTNode *tree = parse_or(&p);

    if (p.has_error) {
        ast_destroy(tree);
        return NULL;
    }

    if (p.current.kind != TOK_EOF) {
        parser_set_error(&p, "Unexpected extraneous tokens after expression end");
        ast_destroy(tree);
        return NULL;
    }

    return tree;
}

/* -------------------------------------------------------------------------
 * Traversals
 * ------------------------------------------------------------------------- */
void ast_preorder(const ASTNode *root) {
    if (!root) return;
    printf("%s ", root->value);
    ast_preorder(root->left);
    ast_preorder(root->right);
}

void ast_inorder(const ASTNode *root) {
    if (!root) return;
    bool is_op = (root->type == NODE_OPERATOR);
    bool is_unary = (is_op && strcmp(root->value, "!") == 0);

    if (is_op && !is_unary) printf("(");

    if (is_unary) {
        printf("!");
        ast_inorder(root->left);
    } else {
        ast_inorder(root->left);
        if (is_op) {
            printf(" %s ", root->value);
        } else {
            printf("%s", root->value);
        }
        ast_inorder(root->right);
    }

    if (is_op && !is_unary) printf(")");
}

void ast_postorder(const ASTNode *root) {
    if (!root) return;
    ast_postorder(root->left);
    ast_postorder(root->right);
    printf("%s ", root->value);
}

/* Visual 2D ASCII Tree Layout (Reverse In-Order display) */
void ast_print_visual(const ASTNode *root, int space) {
    if (!root) return;
    space += COUNT_SPACE;

    ast_print_visual(root->right, space);

    printf("\n");
    for (int i = COUNT_SPACE; i < space; i++) {
        printf(" ");
    }

    if (root->type == NODE_OPERATOR) {
        printf("[%s]\n", root->value);
    } else if (root->type == NODE_IDENTIFIER) {
        printf("<%s>\n", root->value);
    } else {
        printf("(%d)\n", root->num_val);
    }

    ast_print_visual(root->left, space);
}

/* -------------------------------------------------------------------------
 * Tree Metrics: Node Count and Height
 * ------------------------------------------------------------------------- */
int ast_count_nodes(const ASTNode *root) {
    if (!root) return 0;
    return 1 + ast_count_nodes(root->left) + ast_count_nodes(root->right);
}

int ast_height(const ASTNode *root) {
    if (!root) return 0;
    int left_h = ast_height(root->left);
    int right_h = ast_height(root->right);
    return 1 + (left_h > right_h ? left_h : right_h);
}

/* -------------------------------------------------------------------------
 * Environment (Symbol Table)
 * ------------------------------------------------------------------------- */
void env_init(Environment *env) {
    env->count = 0;
}

bool env_set(Environment *env, const char *name, int value) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->bindings[i].name, name) == 0) {
            env->bindings[i].value = value;
            return true;
        }
    }
    if (env->count >= MAX_ENV_SIZE) return false;
    strncpy(env->bindings[env->count].name, name, MAX_VAR_NAME - 1);
    env->bindings[env->count].name[MAX_VAR_NAME - 1] = '\0';
    env->bindings[env->count].value = value;
    env->count++;
    return true;
}

bool env_get(const Environment *env, const char *name, int *out_val) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->bindings[i].name, name) == 0) {
            *out_val = env->bindings[i].value;
            return true;
        }
    }
    return false;
}

void env_print(const Environment *env) {
    printf("+----------------------+------------+\n");
    printf("| Condition / Variable | Value      |\n");
    printf("+----------------------+------------+\n");
    for (int i = 0; i < env->count; i++) {
        printf("| %-20s | %-10d |\n", env->bindings[i].name, env->bindings[i].value);
    }
    printf("+----------------------+------------+\n");
}

/* -------------------------------------------------------------------------
 * AST Evaluation
 * ------------------------------------------------------------------------- */
ASTErrorCode ast_evaluate(const ASTNode *root, const Environment *env, int *out_result, char *unbound_var) {
    if (!root) {
        *out_result = 0;
        return AST_SUCCESS;
    }

    if (root->type == NODE_NUMBER) {
        *out_result = root->num_val;
        return AST_SUCCESS;
    }

    if (root->type == NODE_IDENTIFIER) {
        int val;
        if (!env_get(env, root->value, &val)) {
            if (unbound_var) {
                strncpy(unbound_var, root->value, MAX_VAR_NAME - 1);
                unbound_var[MAX_VAR_NAME - 1] = '\0';
            }
            return AST_ERR_UNBOUND_VAR;
        }
        *out_result = val;
        return AST_SUCCESS;
    }

    /* Unary NOT */
    if (strcmp(root->value, "!") == 0) {
        int val = 0;
        ASTErrorCode err = ast_evaluate(root->left, env, &val, unbound_var);
        if (err != AST_SUCCESS) return err;
        *out_result = (val == 0) ? 1 : 0;
        return AST_SUCCESS;
    }

    /* Binary Operators */
    int left_val = 0, right_val = 0;
    ASTErrorCode err = ast_evaluate(root->left, env, &left_val, unbound_var);
    if (err != AST_SUCCESS) return err;

    err = ast_evaluate(root->right, env, &right_val, unbound_var);
    if (err != AST_SUCCESS) return err;

    if (strcmp(root->value, "<") == 0) {
        *out_result = (left_val < right_val) ? 1 : 0;
    } else if (strcmp(root->value, "<=") == 0) {
        *out_result = (left_val <= right_val) ? 1 : 0;
    } else if (strcmp(root->value, ">") == 0) {
        *out_result = (left_val > right_val) ? 1 : 0;
    } else if (strcmp(root->value, ">=") == 0) {
        *out_result = (left_val >= right_val) ? 1 : 0;
    } else if (strcmp(root->value, "==") == 0) {
        *out_result = (left_val == right_val) ? 1 : 0;
    } else if (strcmp(root->value, "!=") == 0) {
        *out_result = (left_val != right_val) ? 1 : 0;
    } else if (strcmp(root->value, "&&") == 0) {
        *out_result = (left_val && right_val) ? 1 : 0;
    } else if (strcmp(root->value, "||") == 0) {
        *out_result = (left_val || right_val) ? 1 : 0;
    } else {
        return AST_ERR_INVALID_OP;
    }

    return AST_SUCCESS;
}

/* -------------------------------------------------------------------------
 * Intermediate Code Generation: Three-Address Code (TAC) & Bytecode
 * ------------------------------------------------------------------------- */
static int emit_tac(const ASTNode *root, int *temp_counter) {
    if (!root) return -1;

    if (root->type == NODE_NUMBER || root->type == NODE_IDENTIFIER) {
        int t = ++(*temp_counter);
        printf("  t%-2d = %s\n", t, root->value);
        return t;
    }

    if (strcmp(root->value, "!") == 0) {
        int operand = emit_tac(root->left, temp_counter);
        int t = ++(*temp_counter);
        printf("  t%-2d = !t%d\n", t, operand);
        return t;
    }

    int left_t = emit_tac(root->left, temp_counter);
    int right_t = emit_tac(root->right, temp_counter);
    int t = ++(*temp_counter);
    printf("  t%-2d = t%d %s t%d\n", t, left_t, root->value, right_t);
    return t;
}

void ast_generate_tac(const ASTNode *root, int *temp_counter) {
    printf("\n--- Three-Address Code (TAC) Generation ---\n");
    int count = 0;
    int final_t = emit_tac(root, &count);
    if (temp_counter) *temp_counter = count;
    printf("  RULE_DECISION = t%d\n", final_t);
}

static void emit_bytecode(const ASTNode *root) {
    if (!root) return;
    emit_bytecode(root->left);
    emit_bytecode(root->right);

    if (root->type == NODE_NUMBER) {
        printf("  PUSH_CONST  %d\n", root->num_val);
    } else if (root->type == NODE_IDENTIFIER) {
        printf("  LOAD_VAR    %s\n", root->value);
    } else if (root->type == NODE_OPERATOR) {
        if (strcmp(root->value, "!") == 0) {
            printf("  OP_LOGIC_NOT\n");
        } else if (strcmp(root->value, "<") == 0) {
            printf("  OP_CMP_LT\n");
        } else if (strcmp(root->value, "==") == 0) {
            printf("  OP_CMP_EQ\n");
        } else if (strcmp(root->value, "&&") == 0) {
            printf("  OP_LOGIC_AND\n");
        } else if (strcmp(root->value, "||") == 0) {
            printf("  OP_LOGIC_OR\n");
        } else {
            printf("  OP_%s\n", root->value);
        }
    }
}

void ast_generate_bytecode(const ASTNode *root) {
    printf("\n--- Virtual Machine (VM) Bytecode Stack Program ---\n");
    emit_bytecode(root);
    printf("  HALT_EVAL\n");
}

/* -------------------------------------------------------------------------
 * String-Buffered Helpers for GUI & Structured Output (PDF Layout Match)
 * ------------------------------------------------------------------------- */
static void buf_append(char *buf, size_t size, const char *text) {
    if (!buf || size == 0 || !text) return;
    size_t len = strlen(buf);
    if (len >= size - 1) return;
    snprintf(buf + len, size - len, "%s", text);
}

bool env_parse_string(Environment *env, const char *input, char *err_msg, size_t err_size) {
    env_init(env);
    if (err_msg && err_size > 0) err_msg[0] = '\0';
    if (!input) return true;

    char copy[512];
    strncpy(copy, input, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char *tok = strtok(copy, ",;");
    while (tok) {
        while (*tok && isspace((unsigned char)*tok)) tok++;
        if (*tok != '\0') {
            char *eq = strchr(tok, '=');
            if (!eq) {
                if (err_msg) {
                    snprintf(err_msg, err_size, "Invalid value assignment '%s' (use name=number)", tok);
                }
                return false;
            }
            *eq = '\0';
            char *name = tok;
            char *val_str = eq + 1;

            /* Trim trailing spaces from name */
            char *end_name = name + strlen(name) - 1;
            while (end_name >= name && isspace((unsigned char)*end_name)) {
                *end_name-- = '\0';
            }
            /* Trim spaces from val_str */
            while (*val_str && isspace((unsigned char)*val_str)) val_str++;
            char *end_val = val_str + strlen(val_str) - 1;
            while (end_val >= val_str && isspace((unsigned char)*end_val)) {
                *end_val-- = '\0';
            }

            if (strlen(name) == 0 || strlen(val_str) == 0) {
                if (err_msg) {
                    snprintf(err_msg, err_size, "Empty variable name or value in assignment");
                }
                return false;
            }

            char *parse_end = NULL;
            long val = strtol(val_str, &parse_end, 10);
            if (*parse_end != '\0') {
                if (err_msg) {
                    snprintf(err_msg, err_size, "Non-integer value '%s' for '%s'", val_str, name);
                }
                return false;
            }
            env_set(env, name, (int)val);
        }
        tok = strtok(NULL, ",;");
    }
    return true;
}

static void preorder_rec(const ASTNode *root, char *buf, size_t size) {
    if (!root) return;
    if (buf[0] != '\0') buf_append(buf, size, " ");
    buf_append(buf, size, root->value);
    preorder_rec(root->left, buf, size);
    preorder_rec(root->right, buf, size);
}

void ast_preorder_str(const ASTNode *root, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    preorder_rec(root, buf, size);
}

static void inorder_rec(const ASTNode *root, char *buf, size_t size) {
    if (!root) return;
    bool is_op = (root->type == NODE_OPERATOR);
    bool is_unary = (is_op && strcmp(root->value, "!") == 0);

    if (is_op && !is_unary) buf_append(buf, size, "(");
    if (is_unary) {
        buf_append(buf, size, "!");
        inorder_rec(root->left, buf, size);
    } else {
        inorder_rec(root->left, buf, size);
        if (is_op) {
            buf_append(buf, size, " ");
            buf_append(buf, size, root->value);
            buf_append(buf, size, " ");
        } else {
            buf_append(buf, size, root->value);
        }
        inorder_rec(root->right, buf, size);
    }
    if (is_op && !is_unary) buf_append(buf, size, ")");
}

void ast_inorder_str(const ASTNode *root, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    inorder_rec(root, buf, size);
}

static void postorder_rec(const ASTNode *root, char *buf, size_t size) {
    if (!root) return;
    postorder_rec(root->left, buf, size);
    postorder_rec(root->right, buf, size);
    if (buf[0] != '\0') buf_append(buf, size, " ");
    buf_append(buf, size, root->value);
}

void ast_postorder_str(const ASTNode *root, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    postorder_rec(root, buf, size);
}

static void format_tree_rec(const ASTNode *node, const char *prefix, bool is_last, bool is_root,
                            char *buf, size_t size) {
    if (!node) return;
    char line[256];
    char label[96];

    if (node->type == NODE_OPERATOR) {
        snprintf(label, sizeof(label), "OP(%s)", node->value);
    } else if (node->type == NODE_IDENTIFIER) {
        snprintf(label, sizeof(label), "COND(%s)", node->value);
    } else {
        snprintf(label, sizeof(label), "VAL(%d)", node->num_val);
    }

    if (is_root) {
        snprintf(line, sizeof(line), "%s\r\n", label);
    } else {
        snprintf(line, sizeof(line), "%s%s%s\r\n", prefix, is_last ? "\\- " : "|- ", label);
    }
    buf_append(buf, size, line);

    char child_prefix[256];
    if (is_root) {
        child_prefix[0] = '\0';
    } else {
        snprintf(child_prefix, sizeof(child_prefix), "%s%s", prefix, is_last ? "   " : "|  ");
    }

    if (node->left && node->right) {
        format_tree_rec(node->left, child_prefix, false, false, buf, size);
        format_tree_rec(node->right, child_prefix, true, false, buf, size);
    } else if (node->left) {
        format_tree_rec(node->left, child_prefix, true, false, buf, size);
    } else if (node->right) {
        format_tree_rec(node->right, child_prefix, true, false, buf, size);
    }
}

void ast_format_tree_str(const ASTNode *root, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    format_tree_rec(root, "", true, true, buf, size);
}

static void format_operand_label(const ASTNode *node, const Environment *env, char *out, size_t size) {
    if (node->type == NODE_NUMBER) {
        snprintf(out, size, "%d", node->num_val);
    } else if (node->type == NODE_IDENTIFIER) {
        int val = 0;
        if (env && env_get(env, node->value, &val)) {
            snprintf(out, size, "%s(%d)", node->value, val);
        } else {
            snprintf(out, size, "%s", node->value);
        }
    } else {
        snprintf(out, size, "%s", node->value);
    }
}

static void emit_tac_str(const ASTNode *root, const Environment *env, int *temp_counter,
                         char *result_name, size_t res_size, char *buf, size_t buf_size) {
    if (!root) {
        snprintf(result_name, res_size, "0");
        return;
    }

    if (root->type == NODE_NUMBER || root->type == NODE_IDENTIFIER) {
        format_operand_label(root, env, result_name, res_size);
        return;
    }

    char line[384];
    if (strcmp(root->value, "!") == 0) {
        char child_res[96];
        emit_tac_str(root->left, env, temp_counter, child_res, sizeof(child_res), buf, buf_size);
        int t = ++(*temp_counter);
        snprintf(result_name, res_size, "t%d", t);
        snprintf(line, sizeof(line), "t%d = !%s\r\n", t, child_res);
        buf_append(buf, buf_size, line);
        return;
    }

    char left_res[96], right_res[96];
    emit_tac_str(root->left, env, temp_counter, left_res, sizeof(left_res), buf, buf_size);
    emit_tac_str(root->right, env, temp_counter, right_res, sizeof(right_res), buf, buf_size);
    int t = ++(*temp_counter);
    snprintf(result_name, res_size, "t%d", t);
    snprintf(line, sizeof(line), "t%d = %s %s %s\r\n", t, left_res, root->value, right_res);
    buf_append(buf, buf_size, line);
}

static void emit_vm_str(const ASTNode *root, const Environment *env, char *buf, size_t buf_size) {
    if (!root) return;
    emit_vm_str(root->left, env, buf, buf_size);
    emit_vm_str(root->right, env, buf, buf_size);

    char line[256];
    if (root->type == NODE_NUMBER) {
        snprintf(line, sizeof(line), "PUSH_VAL %d\r\n", root->num_val);
        buf_append(buf, buf_size, line);
    } else if (root->type == NODE_IDENTIFIER) {
        int val = 0;
        if (env && env_get(env, root->value, &val)) {
            snprintf(line, sizeof(line), "LOAD_COND %s [%d]\r\n", root->value, val);
        } else {
            snprintf(line, sizeof(line), "LOAD_COND %s\r\n", root->value);
        }
        buf_append(buf, buf_size, line);
    } else if (root->type == NODE_OPERATOR) {
        if (strcmp(root->value, "!") == 0) buf_append(buf, buf_size, "NOT_COND\r\n");
        else if (strcmp(root->value, "<") == 0) buf_append(buf, buf_size, "CMP_LT\r\n");
        else if (strcmp(root->value, "<=") == 0) buf_append(buf, buf_size, "CMP_LTE\r\n");
        else if (strcmp(root->value, ">") == 0) buf_append(buf, buf_size, "CMP_GT\r\n");
        else if (strcmp(root->value, ">=") == 0) buf_append(buf, buf_size, "CMP_GTE\r\n");
        else if (strcmp(root->value, "==") == 0) buf_append(buf, buf_size, "CMP_EQ\r\n");
        else if (strcmp(root->value, "!=") == 0) buf_append(buf, buf_size, "CMP_NEQ\r\n");
        else if (strcmp(root->value, "&&") == 0) buf_append(buf, buf_size, "AND_COND\r\n");
        else if (strcmp(root->value, "||") == 0) buf_append(buf, buf_size, "OR_COND\r\n");
    }
}

void ast_generate_tac_vm_str(const ASTNode *root, const Environment *env, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    if (!root) return;

    int temp_counter = 0;
    char final_res[96] = {0};
    emit_tac_str(root, env, &temp_counter, final_res, sizeof(final_res), buf, size);

    char res_line[128];
    snprintf(res_line, sizeof(res_line), "RESULT %s\r\n", final_res);
    buf_append(buf, size, res_line);

    emit_vm_str(root, env, buf, size);
    buf_append(buf, size, "HALT\r\n");
}
