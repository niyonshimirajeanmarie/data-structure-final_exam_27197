/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 * Header: Array-based Stack ADT Interface (Token, TokenStack, NumStack, CharStack)
 */

#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define STACK_CAPACITY 64
#define MAX_TOKEN_LEN  32
#define MAX_TOKENS     128

/* Stack Error / Status Codes */
typedef enum {
    STACK_OK = 0,
    STACK_ERR_UNDERFLOW,
    STACK_ERR_OVERFLOW,
    STACK_ERR_DIV_ZERO,
    STACK_ERR_INVALID_SYNTAX
} StackStatus;

/* Token classification for tokenizer & Shunting-Yard converter */
typedef enum {
    TOKEN_NUMBER = 0,
    TOKEN_IDENT,
    TOKEN_OPERATOR,
    TOKEN_LPAREN,
    TOKEN_RPAREN
} ExprTokenKind;

/* Structured lexical Token */
typedef struct {
    ExprTokenKind type;
    char text[MAX_TOKEN_LEN];
    double num_val;
} Token;

/* Character Stack for basic ADT demonstrations */
typedef struct {
    char data[STACK_CAPACITY];
    int top;
} CharStack;

/* Numeric Stack for Postfix Evaluation */
typedef struct {
    double data[STACK_CAPACITY];
    int top;
} NumStack;

/* Token Stack for Infix -> Postfix / Prefix Operator & Delimiter Storage */
typedef struct {
    Token data[STACK_CAPACITY];
    int top;
} TokenStack;

/* --- CharStack Operations (Question 2.a) --- */
void char_stack_init(CharStack *s);
bool char_stack_is_empty(const CharStack *s);
bool char_stack_is_full(const CharStack *s);
StackStatus char_stack_push(CharStack *s, char val);
StackStatus char_stack_pop(CharStack *s, char *out_val);
StackStatus char_stack_peek(const CharStack *s, char *out_val);
void char_stack_to_string(const CharStack *s, char *buffer, size_t buf_size);

/* --- NumStack Operations (Question 2.a & 2.d) --- */
void num_stack_init(NumStack *s);
bool num_stack_is_empty(const NumStack *s);
bool num_stack_is_full(const NumStack *s);
StackStatus num_stack_push(NumStack *s, double val);
StackStatus num_stack_pop(NumStack *s, double *out_val);
StackStatus num_stack_peek(const NumStack *s, double *out_val);
void num_stack_to_string(const NumStack *s, char *buffer, size_t buf_size);

/* --- TokenStack Operations (Question 2.a, 2.b & 2.c) --- */
void token_stack_init(TokenStack *s);
bool token_stack_is_empty(const TokenStack *s);
bool token_stack_is_full(const TokenStack *s);
StackStatus token_stack_push(TokenStack *s, Token tok);
StackStatus token_stack_pop(TokenStack *s, Token *out_tok);
StackStatus token_stack_peek(const TokenStack *s, Token *out_tok);
void token_stack_to_string(const TokenStack *s, char *buffer, size_t buf_size);

#endif /* STACK_H */
