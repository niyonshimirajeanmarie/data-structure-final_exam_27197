#ifndef CONVERTER_H
#define CONVERTER_H

#include "stack.h"

#define MAX_STEPS 128

typedef struct {
    int step_num;
    char token[MAX_TOKEN_LEN];
    char action[128];
    char stack_state[128];
    char output_state[256];
} TraceStep;

typedef struct {
    TraceStep steps[MAX_STEPS];
    int count;
} TraceLog;

StackStatus tokenize_infix(const char *infix, Token *out_tokens, int max_tokens, int *out_count);

StackStatus infix_to_postfix(const char *infix, char *postfix, size_t max_len, TraceLog *trace);
StackStatus infix_to_prefix(const char *infix, char *prefix, size_t max_len, TraceLog *trace);
StackStatus evaluate_postfix(const char *postfix, double *result, TraceLog *trace);

void trace_init(TraceLog *trace);
void print_trace_table(const TraceLog *trace, const char *title);
void trace_format_str(const TraceLog *trace, char *buf, size_t size);
int get_precedence(char op);
bool is_operator(char c);

#endif
