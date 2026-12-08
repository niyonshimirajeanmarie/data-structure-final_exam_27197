/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 * Header: Tokenizer, Converter & Evaluator API with Step-by-Step Stack Tracing
 */

#ifndef CONVERTER_H
#define CONVERTER_H

#include "stack.h"

#define MAX_STEPS 128

/* Representation of an individual major step during conversion/evaluation */
typedef struct {
    int step_num;
    char token[MAX_TOKEN_LEN];
    char action[128];
    char stack_state[128];
    char output_state[256];
} TraceStep;

/* Trace Log container */
typedef struct {
    TraceStep steps[MAX_STEPS];
    int count;
} TraceLog;

/* Tokenizer (supports multi-digit numbers, decimals, identifiers, unary minus '~') */
StackStatus tokenize_infix(const char *infix, Token *out_tokens, int max_tokens, int *out_count);

/* Conversion & Evaluation Functions */
StackStatus infix_to_postfix(const char *infix, char *postfix, size_t max_len, TraceLog *trace);
StackStatus infix_to_prefix(const char *infix, char *prefix, size_t max_len, TraceLog *trace);
StackStatus evaluate_postfix(const char *postfix, double *result, TraceLog *trace);

/* Utility and Formatting */
void trace_init(TraceLog *trace);
void print_trace_table(const TraceLog *trace, const char *title);
void trace_format_str(const TraceLog *trace, char *buf, size_t size);
int get_precedence(char op);
bool is_operator(char c);

#endif /* CONVERTER_H */
