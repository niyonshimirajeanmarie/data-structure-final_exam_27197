/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter
 * Implementation: Tokenizer, Shunting-Yard (Postfix/Prefix), & Postfix Evaluator
 * Supports multi-digit numbers, decimals, identifiers, unary minus ('~'),
 * operator precedence, associativity, and overflow/underflow/div-by-zero checks.
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 */

#include "converter.h"
#include <ctype.h>
#include <math.h>

void trace_init(TraceLog *trace) {
    if (trace) {
        trace->count = 0;
    }
}

static void trace_add(TraceLog *trace, const char *token, const char *action,
                      const char *stack_state, const char *output_state) {
    if (!trace || trace->count >= MAX_STEPS) return;
    TraceStep *step = &trace->steps[trace->count++];
    step->step_num = trace->count;
    strncpy(step->token, token, MAX_TOKEN_LEN - 1);
    step->token[MAX_TOKEN_LEN - 1] = '\0';
    strncpy(step->action, action, sizeof(step->action) - 1);
    step->action[sizeof(step->action) - 1] = '\0';
    strncpy(step->stack_state, stack_state, sizeof(step->stack_state) - 1);
    step->stack_state[sizeof(step->stack_state) - 1] = '\0';
    strncpy(step->output_state, output_state, sizeof(step->output_state) - 1);
    step->output_state[sizeof(step->output_state) - 1] = '\0';
}

void print_trace_table(const TraceLog *trace, const char *title) {
    if (!trace) return;
    printf("\n========================================================================================\n");
    printf("  STEP-BY-STEP STACK TRACE TABLE: %s\n", title);
    printf("========================================================================================\n");
    printf("| Step | Token | %-32s | %-16s | %-20s |\n", "Action Performed", "Stack Contents", "Current Output");
    printf("+------+-------+----------------------------------+------------------+----------------------+\n");

    for (int i = 0; i < trace->count; i++) {
        const TraceStep *s = &trace->steps[i];
        printf("| %-4d | %-5s | %-32s | %-16s | %-20s |\n",
               s->step_num, s->token, s->action, s->stack_state, s->output_state);
    }
    printf("+------+-------+----------------------------------+------------------+----------------------+\n\n");
}

void trace_format_str(const TraceLog *trace, char *buf, size_t size) {
    if (!buf || size == 0) return;
    buf[0] = '\0';
    if (!trace) return;

    size_t offset = 0;
    for (int i = 0; i < trace->count; i++) {
        const TraceStep *s = &trace->steps[i];
        int written = snprintf(buf + offset, size - offset,
                               "%d. '%s' -> %s | Stack: %s | Output: %s\r\n",
                               s->step_num, s->token, s->action,
                               s->stack_state,
                               s->output_state[0] ? s->output_state : "(empty)");
        if (written < 0 || (size_t)written >= size - offset) break;
        offset += (size_t)written;
    }
}

bool is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '%' || c == '~');
}

int get_precedence(char op) {
    switch (op) {
        case '~': return 4; /* Unary minus (highest precedence) */
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default:  return 0;
    }
}

static bool is_right_associative(char op) {
    return (op == '^' || op == '~');
}

static void append_token_text(char *out, size_t max_len, const char *tok_text) {
    size_t len = strlen(out);
    if (len > 0 && out[len - 1] != ' ') {
        if (len < max_len - 1) {
            out[len++] = ' ';
            out[len] = '\0';
        }
    }
    if (len < max_len - 1) {
        snprintf(out + len, max_len - len, "%s", tok_text);
    }
}

/* -------------------------------------------------------------------------
 * Lexical Tokenizer (handles multi-digit numbers, decimals, identifiers,
 * parentheses, binary operators, and unary minus '~')
 * ------------------------------------------------------------------------- */
StackStatus tokenize_infix(const char *infix, Token *out_tokens, int max_tokens, int *out_count) {
    if (!infix || !out_tokens || !out_count) return STACK_ERR_INVALID_SYNTAX;
    int count = 0;
    int len = (int)strlen(infix);
    int i = 0;
    bool expect_operand = true; /* Tracks whether '-' is unary or binary */

    while (i < len) {
        char c = infix[i];
        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }
        if (count >= max_tokens) {
            return STACK_ERR_OVERFLOW;
        }

        /* Numbers (multi-digit & decimal) */
        if (isdigit((unsigned char)c) || (c == '.' && isdigit((unsigned char)infix[i + 1]))) {
            if (!expect_operand) return STACK_ERR_INVALID_SYNTAX;
            int start = i;
            int dot_count = 0;
            while (i < len && (isdigit((unsigned char)infix[i]) || infix[i] == '.')) {
                if (infix[i] == '.') dot_count++;
                if (dot_count > 1) return STACK_ERR_INVALID_SYNTAX;
                i++;
            }
            int tlen = i - start;
            if (tlen >= MAX_TOKEN_LEN) tlen = MAX_TOKEN_LEN - 1;
            Token tok = {0};
            tok.type = TOKEN_NUMBER;
            strncpy(tok.text, infix + start, (size_t)tlen);
            tok.text[tlen] = '\0';
            tok.num_val = strtod(tok.text, NULL);
            out_tokens[count++] = tok;
            expect_operand = false;
            continue;
        }

        /* Identifiers (e.g. A, B, x1) */
        if (isalpha((unsigned char)c) || c == '_') {
            if (!expect_operand) return STACK_ERR_INVALID_SYNTAX;
            int start = i;
            while (i < len && (isalnum((unsigned char)infix[i]) || infix[i] == '_')) {
                i++;
            }
            int tlen = i - start;
            if (tlen >= MAX_TOKEN_LEN) tlen = MAX_TOKEN_LEN - 1;
            Token tok = {0};
            tok.type = TOKEN_IDENT;
            strncpy(tok.text, infix + start, (size_t)tlen);
            tok.text[tlen] = '\0';
            out_tokens[count++] = tok;
            expect_operand = false;
            continue;
        }

        /* Left parenthesis */
        if (c == '(') {
            if (!expect_operand) return STACK_ERR_INVALID_SYNTAX;
            Token tok = {0};
            tok.type = TOKEN_LPAREN;
            strcpy(tok.text, "(");
            out_tokens[count++] = tok;
            i++;
            expect_operand = true;
            continue;
        }

        /* Right parenthesis */
        if (c == ')') {
            if (expect_operand) return STACK_ERR_INVALID_SYNTAX;
            Token tok = {0};
            tok.type = TOKEN_RPAREN;
            strcpy(tok.text, ")");
            out_tokens[count++] = tok;
            i++;
            expect_operand = false;
            continue;
        }

        /* Operators (+, -, *, /, %, ^) + Unary Minus detection */
        if (is_operator(c) && c != '~') {
            Token tok = {0};
            tok.type = TOKEN_OPERATOR;
            if (c == '-' && expect_operand) {
                /* Unary minus encoded internally as '~' */
                strcpy(tok.text, "~");
                out_tokens[count++] = tok;
                i++;
                expect_operand = true;
                continue;
            }
            if (expect_operand) {
                return STACK_ERR_INVALID_SYNTAX;
            }
            tok.text[0] = c;
            tok.text[1] = '\0';
            out_tokens[count++] = tok;
            i++;
            expect_operand = true;
            continue;
        }

        return STACK_ERR_INVALID_SYNTAX;
    }

    if (count == 0 || expect_operand) {
        return STACK_ERR_INVALID_SYNTAX;
    }

    *out_count = count;
    return STACK_OK;
}

/* -------------------------------------------------------------------------
 * Infix to Postfix Conversion (Question 2.b) using TokenStack
 * ------------------------------------------------------------------------- */
StackStatus infix_to_postfix(const char *infix, char *postfix, size_t max_len, TraceLog *trace) {
    Token tokens[MAX_TOKENS];
    int token_count = 0;
    StackStatus lex_st = tokenize_infix(infix, tokens, MAX_TOKENS, &token_count);
    if (lex_st != STACK_OK) return lex_st;

    TokenStack stack;
    token_stack_init(&stack);
    trace_init(trace);
    postfix[0] = '\0';

    char stack_buf[128];

    for (int i = 0; i < token_count; i++) {
        Token tok = tokens[i];

        if (tok.type == TOKEN_NUMBER || tok.type == TOKEN_IDENT) {
            append_token_text(postfix, max_len, tok.text);
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, "Append operand to output", stack_buf, postfix);
        } else if (tok.type == TOKEN_LPAREN) {
            StackStatus st = token_stack_push(&stack, tok);
            if (st != STACK_OK) return st;
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, "Push '(' onto stack", stack_buf, postfix);
        } else if (tok.type == TOKEN_RPAREN) {
            Token top_tok;
            while (!token_stack_is_empty(&stack) &&
                   token_stack_peek(&stack, &top_tok) == STACK_OK &&
                   top_tok.type != TOKEN_LPAREN) {
                token_stack_pop(&stack, &top_tok);
                append_token_text(postfix, max_len, top_tok.text);

                char act[64];
                snprintf(act, sizeof(act), "Pop operator '%s' to output", top_tok.text);
                token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
                trace_add(trace, ")", act, stack_buf, postfix);
            }
            if (token_stack_is_empty(&stack)) {
                return STACK_ERR_INVALID_SYNTAX;
            }
            token_stack_pop(&stack, &top_tok); /* Discard '(' */
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, ")", "Discard matching '(' from stack", stack_buf, postfix);
        } else if (tok.type == TOKEN_OPERATOR) {
            char c = tok.text[0];
            Token top_tok;
            while (!token_stack_is_empty(&stack) &&
                   token_stack_peek(&stack, &top_tok) == STACK_OK &&
                   top_tok.type == TOKEN_OPERATOR) {
                int prec_curr = get_precedence(c);
                int prec_top  = get_precedence(top_tok.text[0]);

                if ((prec_top > prec_curr) || (prec_top == prec_curr && !is_right_associative(c))) {
                    token_stack_pop(&stack, &top_tok);
                    append_token_text(postfix, max_len, top_tok.text);

                    char act[64];
                    snprintf(act, sizeof(act), "Pop higher/equal op '%s'", top_tok.text);
                    token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
                    trace_add(trace, tok.text, act, stack_buf, postfix);
                } else {
                    break;
                }
            }
            StackStatus st = token_stack_push(&stack, tok);
            if (st != STACK_OK) return st;

            char act[64];
            snprintf(act, sizeof(act), "Push operator '%s'", tok.text);
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, act, stack_buf, postfix);
        }
    }

    while (!token_stack_is_empty(&stack)) {
        Token top_tok;
        token_stack_pop(&stack, &top_tok);
        if (top_tok.type == TOKEN_LPAREN || top_tok.type == TOKEN_RPAREN) {
            return STACK_ERR_INVALID_SYNTAX;
        }
        append_token_text(postfix, max_len, top_tok.text);

        char act[64];
        snprintf(act, sizeof(act), "Pop remaining operator '%s'", top_tok.text);
        token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
        trace_add(trace, "<EOF>", act, stack_buf, postfix);
    }

    return STACK_OK;
}

/* -------------------------------------------------------------------------
 * Infix to Prefix Conversion (Question 2.c) using Token-Aware Reversal
 * Preserves multi-digit numbers and identifiers intact.
 * ------------------------------------------------------------------------- */
StackStatus infix_to_prefix(const char *infix, char *prefix, size_t max_len, TraceLog *trace) {
    Token tokens[MAX_TOKENS];
    int token_count = 0;
    StackStatus lex_st = tokenize_infix(infix, tokens, MAX_TOKENS, &token_count);
    if (lex_st != STACK_OK) return lex_st;

    /* Step 1: Reverse token array and swap '(' <-> ')' */
    Token rev_tokens[MAX_TOKENS];
    for (int i = 0; i < token_count; i++) {
        Token t = tokens[token_count - 1 - i];
        if (t.type == TOKEN_LPAREN) {
            t.type = TOKEN_RPAREN;
            strcpy(t.text, ")");
        } else if (t.type == TOKEN_RPAREN) {
            t.type = TOKEN_LPAREN;
            strcpy(t.text, "(");
        }
        rev_tokens[i] = t;
    }

    /* Step 2: Modified Shunting-Yard on reversed token stream */
    TokenStack stack;
    token_stack_init(&stack);
    trace_init(trace);

    Token out_list[MAX_TOKENS];
    int out_count = 0;
    char intermediate[256] = {0};
    char stack_buf[128];

    for (int i = 0; i < token_count; i++) {
        Token tok = rev_tokens[i];

        if (tok.type == TOKEN_NUMBER || tok.type == TOKEN_IDENT) {
            if (out_count >= MAX_TOKENS) return STACK_ERR_OVERFLOW;
            out_list[out_count++] = tok;
            append_token_text(intermediate, sizeof(intermediate), tok.text);
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, "Append operand to reversed stream", stack_buf, intermediate);
        } else if (tok.type == TOKEN_LPAREN) {
            StackStatus st = token_stack_push(&stack, tok);
            if (st != STACK_OK) return st;
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, "Push swapped '('", stack_buf, intermediate);
        } else if (tok.type == TOKEN_RPAREN) {
            Token top_tok;
            while (!token_stack_is_empty(&stack) &&
                   token_stack_peek(&stack, &top_tok) == STACK_OK &&
                   top_tok.type != TOKEN_LPAREN) {
                token_stack_pop(&stack, &top_tok);
                if (out_count >= MAX_TOKENS) return STACK_ERR_OVERFLOW;
                out_list[out_count++] = top_tok;
                append_token_text(intermediate, sizeof(intermediate), top_tok.text);

                char act[64];
                snprintf(act, sizeof(act), "Pop operator '%s'", top_tok.text);
                token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
                trace_add(trace, ")", act, stack_buf, intermediate);
            }
            if (token_stack_is_empty(&stack)) return STACK_ERR_INVALID_SYNTAX;
            token_stack_pop(&stack, &top_tok);
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, ")", "Discard swapped '('", stack_buf, intermediate);
        } else if (tok.type == TOKEN_OPERATOR) {
            char c = tok.text[0];
            Token top_tok;
            while (!token_stack_is_empty(&stack) &&
                   token_stack_peek(&stack, &top_tok) == STACK_OK &&
                   top_tok.type == TOKEN_OPERATOR) {
                int prec_curr = get_precedence(c);
                int prec_top  = get_precedence(top_tok.text[0]);

                if (prec_top > prec_curr || (prec_top == prec_curr && is_right_associative(c))) {
                    token_stack_pop(&stack, &top_tok);
                    if (out_count >= MAX_TOKENS) return STACK_ERR_OVERFLOW;
                    out_list[out_count++] = top_tok;
                    append_token_text(intermediate, sizeof(intermediate), top_tok.text);

                    char act[64];
                    snprintf(act, sizeof(act), "Pop op '%s' (prefix precedence)", top_tok.text);
                    token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
                    trace_add(trace, tok.text, act, stack_buf, intermediate);
                } else {
                    break;
                }
            }
            StackStatus st = token_stack_push(&stack, tok);
            if (st != STACK_OK) return st;

            char act[64];
            snprintf(act, sizeof(act), "Push op '%s'", tok.text);
            token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok.text, act, stack_buf, intermediate);
        }
    }

    while (!token_stack_is_empty(&stack)) {
        Token top_tok;
        token_stack_pop(&stack, &top_tok);
        if (top_tok.type == TOKEN_LPAREN || top_tok.type == TOKEN_RPAREN) {
            return STACK_ERR_INVALID_SYNTAX;
        }
        if (out_count >= MAX_TOKENS) return STACK_ERR_OVERFLOW;
        out_list[out_count++] = top_tok;
        append_token_text(intermediate, sizeof(intermediate), top_tok.text);

        char act[64];
        snprintf(act, sizeof(act), "Pop remaining op '%s'", top_tok.text);
        token_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
        trace_add(trace, "<EOF>", act, stack_buf, intermediate);
    }

    /* Step 3: Reverse output token list to obtain final Prefix expression */
    prefix[0] = '\0';
    for (int i = out_count - 1; i >= 0; i--) {
        append_token_text(prefix, max_len, out_list[i].text);
    }

    return STACK_OK;
}

/* -------------------------------------------------------------------------
 * Postfix Evaluation (Question 2.d) using NumStack
 * Supports +, -, *, /, %, ^, and unary minus '~'
 * ------------------------------------------------------------------------- */
StackStatus evaluate_postfix(const char *postfix, double *result, TraceLog *trace) {
    NumStack stack;
    num_stack_init(&stack);
    trace_init(trace);

    char copy_pf[512];
    strncpy(copy_pf, postfix, sizeof(copy_pf) - 1);
    copy_pf[sizeof(copy_pf) - 1] = '\0';

    char stack_buf[128];
    char *tok = strtok(copy_pf, " \t\r\n");

    while (tok != NULL) {
        if (strlen(tok) == 1 && is_operator(tok[0])) {
            char op = tok[0];
            double res = 0.0;
            char act[128];

            if (op == '~') {
                /* Unary negation */
                double op1;
                if (num_stack_pop(&stack, &op1) != STACK_OK) {
                    return STACK_ERR_UNDERFLOW;
                }
                res = -op1;
                snprintf(act, sizeof(act), "Pop %.2g -> Unary -(%.2g) = %.2g", op1, op1, res);
            } else {
                double op2, op1;
                if (num_stack_pop(&stack, &op2) != STACK_OK || num_stack_pop(&stack, &op1) != STACK_OK) {
                    return STACK_ERR_UNDERFLOW;
                }

                if (op == '+') {
                    res = op1 + op2;
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g + %.2g = %.2g", op2, op1, op1, op2, res);
                } else if (op == '-') {
                    res = op1 - op2;
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g - %.2g = %.2g", op2, op1, op1, op2, res);
                } else if (op == '*') {
                    res = op1 * op2;
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g * %.2g = %.2g", op2, op1, op1, op2, res);
                } else if (op == '/') {
                    if (op2 == 0.0) {
                        return STACK_ERR_DIV_ZERO;
                    }
                    res = op1 / op2;
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g / %.2g = %.4g", op2, op1, op1, op2, res);
                } else if (op == '%') {
                    if (op2 == 0.0) {
                        return STACK_ERR_DIV_ZERO;
                    }
                    res = fmod(op1, op2);
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g %% %.2g = %.4g", op2, op1, op1, op2, res);
                } else if (op == '^') {
                    res = pow(op1, op2);
                    snprintf(act, sizeof(act), "Pop %.2g, %.2g -> %.2g ^ %.2g = %.4g", op2, op1, op1, op2, res);
                }
            }

            StackStatus st = num_stack_push(&stack, res);
            if (st != STACK_OK) return st;

            num_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            char out_str[48];
            if (res == (long)res) {
                snprintf(out_str, sizeof(out_str), "Intermediate: %ld", (long)res);
            } else {
                snprintf(out_str, sizeof(out_str), "Intermediate: %.2f", res);
            }
            trace_add(trace, tok, act, stack_buf, out_str);
        } else {
            char *endptr = NULL;
            double val = strtod(tok, &endptr);
            if (*endptr != '\0') {
                return STACK_ERR_INVALID_SYNTAX;
            }

            StackStatus st = num_stack_push(&stack, val);
            if (st != STACK_OK) return st;

            char act[64];
            snprintf(act, sizeof(act), "Push operand %.4g", val);
            num_stack_to_string(&stack, stack_buf, sizeof(stack_buf));
            trace_add(trace, tok, act, stack_buf, "-");
        }

        tok = strtok(NULL, " \t\r\n");
    }

    double final_val;
    if (num_stack_pop(&stack, &final_val) != STACK_OK) {
        return STACK_ERR_UNDERFLOW;
    }
    if (!num_stack_is_empty(&stack)) {
        return STACK_ERR_INVALID_SYNTAX;
    }

    *result = final_val;
    return STACK_OK;
}
