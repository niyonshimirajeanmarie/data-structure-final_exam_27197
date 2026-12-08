/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter
 * Implementation: Array-based Stack ADT with Overflow/Underflow Protection
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 */

#include "stack.h"

/* -------------------------------------------------------------------------
 * CharStack Implementation
 * ------------------------------------------------------------------------- */
void char_stack_init(CharStack *s) {
    s->top = -1;
}

bool char_stack_is_empty(const CharStack *s) {
    return s->top == -1;
}

bool char_stack_is_full(const CharStack *s) {
    return s->top >= STACK_CAPACITY - 1;
}

StackStatus char_stack_push(CharStack *s, char val) {
    if (char_stack_is_full(s)) {
        return STACK_ERR_OVERFLOW;
    }
    s->data[++(s->top)] = val;
    return STACK_OK;
}

StackStatus char_stack_pop(CharStack *s, char *out_val) {
    if (char_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_val) {
        *out_val = s->data[(s->top)--];
    } else {
        (s->top)--;
    }
    return STACK_OK;
}

StackStatus char_stack_peek(const CharStack *s, char *out_val) {
    if (char_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_val) {
        *out_val = s->data[s->top];
    }
    return STACK_OK;
}

void char_stack_to_string(const CharStack *s, char *buffer, size_t buf_size) {
    if (char_stack_is_empty(s)) {
        snprintf(buffer, buf_size, "[]");
        return;
    }
    size_t offset = 0;
    offset += snprintf(buffer + offset, buf_size - offset, "[");
    for (int i = 0; i <= s->top; i++) {
        offset += snprintf(buffer + offset, buf_size - offset, "%c%s",
                           s->data[i], (i == s->top) ? "" : ", ");
        if (offset >= buf_size - 1) break;
    }
    snprintf(buffer + offset, buf_size - offset, "]");
}

/* -------------------------------------------------------------------------
 * NumStack Implementation
 * ------------------------------------------------------------------------- */
void num_stack_init(NumStack *s) {
    s->top = -1;
}

bool num_stack_is_empty(const NumStack *s) {
    return s->top == -1;
}

bool num_stack_is_full(const NumStack *s) {
    return s->top >= STACK_CAPACITY - 1;
}

StackStatus num_stack_push(NumStack *s, double val) {
    if (num_stack_is_full(s)) {
        return STACK_ERR_OVERFLOW;
    }
    s->data[++(s->top)] = val;
    return STACK_OK;
}

StackStatus num_stack_pop(NumStack *s, double *out_val) {
    if (num_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_val) {
        *out_val = s->data[(s->top)--];
    } else {
        (s->top)--;
    }
    return STACK_OK;
}

StackStatus num_stack_peek(const NumStack *s, double *out_val) {
    if (num_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_val) {
        *out_val = s->data[s->top];
    }
    return STACK_OK;
}

void num_stack_to_string(const NumStack *s, char *buffer, size_t buf_size) {
    if (num_stack_is_empty(s)) {
        snprintf(buffer, buf_size, "[]");
        return;
    }
    size_t offset = 0;
    offset += snprintf(buffer + offset, buf_size - offset, "[");
    for (int i = 0; i <= s->top; i++) {
        if (s->data[i] == (long)s->data[i]) {
            offset += snprintf(buffer + offset, buf_size - offset, "%ld%s",
                               (long)s->data[i], (i == s->top) ? "" : ", ");
        } else {
            offset += snprintf(buffer + offset, buf_size - offset, "%.2f%s",
                               s->data[i], (i == s->top) ? "" : ", ");
        }
        if (offset >= buf_size - 1) break;
    }
    snprintf(buffer + offset, buf_size - offset, "]");
}

/* -------------------------------------------------------------------------
 * TokenStack Implementation
 * ------------------------------------------------------------------------- */
void token_stack_init(TokenStack *s) {
    s->top = -1;
}

bool token_stack_is_empty(const TokenStack *s) {
    return s->top == -1;
}

bool token_stack_is_full(const TokenStack *s) {
    return s->top >= STACK_CAPACITY - 1;
}

StackStatus token_stack_push(TokenStack *s, Token tok) {
    if (token_stack_is_full(s)) {
        return STACK_ERR_OVERFLOW;
    }
    s->data[++(s->top)] = tok;
    return STACK_OK;
}

StackStatus token_stack_pop(TokenStack *s, Token *out_tok) {
    if (token_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_tok) {
        *out_tok = s->data[(s->top)--];
    } else {
        (s->top)--;
    }
    return STACK_OK;
}

StackStatus token_stack_peek(const TokenStack *s, Token *out_tok) {
    if (token_stack_is_empty(s)) {
        return STACK_ERR_UNDERFLOW;
    }
    if (out_tok) {
        *out_tok = s->data[s->top];
    }
    return STACK_OK;
}

void token_stack_to_string(const TokenStack *s, char *buffer, size_t buf_size) {
    if (token_stack_is_empty(s)) {
        snprintf(buffer, buf_size, "[]");
        return;
    }
    size_t offset = 0;
    offset += snprintf(buffer + offset, buf_size - offset, "[");
    for (int i = 0; i <= s->top; i++) {
        offset += snprintf(buffer + offset, buf_size - offset, "%s%s",
                           s->data[i].text, (i == s->top) ? "" : ", ");
        if (offset >= buf_size - 1) break;
    }
    snprintf(buffer + offset, buf_size - offset, "]");
}
