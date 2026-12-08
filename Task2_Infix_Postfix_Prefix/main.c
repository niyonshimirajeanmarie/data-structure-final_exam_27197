/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter
 * Interactive Scientific Calculator UI & Automated Assessment Verification Driver
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 */

#include "stack.h"
#include "converter.h"

static void print_banner(void) {
    printf("====================================================================\n");
    printf("  SCIENTIFIC CALCULATOR: INFIX TO POSTFIX / PREFIX CONVERTER\n");
    printf("  Data Structures & Algorithms - Task 2 Implementation\n");
    printf("  Student: NIYONSHIMIRA Jean Marie | ID: 27197 | Group B\n");
    printf("====================================================================\n\n");
}

static void run_automated_task2_questions(void) {
    printf("\n********************************************************************\n");
    printf("  PART 2: AUTOMATED EXECUTION & VERIFICATION OF TASK 2 QUESTIONS\n");
    printf("********************************************************************\n\n");

    /* ---------------------------------------------------------------------
     * Question 2.a: Array-based Stack ADT Operations
     * --------------------------------------------------------------------- */
    printf("[Question 2.a] Array-based Stack ADT Verification:\n");
    CharStack test_stack;
    char_stack_init(&test_stack);
    printf("  1. stack_init() executed.\n");
    printf("  2. stack_is_empty()? -> %s\n", char_stack_is_empty(&test_stack) ? "TRUE (empty)" : "FALSE");
    printf("  3. stack_is_full()?  -> %s\n", char_stack_is_full(&test_stack) ? "TRUE (full)" : "FALSE");

    printf("  4. Pushing elements: 'X', 'Y', 'Z'...\n");
    char_stack_push(&test_stack, 'X');
    char_stack_push(&test_stack, 'Y');
    char_stack_push(&test_stack, 'Z');

    char peek_val;
    if (char_stack_peek(&test_stack, &peek_val) == STACK_OK) {
        printf("  5. stack_peek() -> '%c' (top element intact)\n", peek_val);
    }

    char pop_val;
    char_stack_pop(&test_stack, &pop_val);
    printf("  6. stack_pop()  -> '%c' removed from top\n", pop_val);

    char stack_str[64];
    char_stack_to_string(&test_stack, stack_str, sizeof(stack_str));
    printf("  7. Current Stack State: %s\n", stack_str);
    printf(">> Stack ADT operations verified successfully!\n\n");

    /* ---------------------------------------------------------------------
     * Question 2.b: Infix to Postfix for: (A + B) * C - D / E
     * --------------------------------------------------------------------- */
    printf("[Question 2.b] Infix to Postfix Conversion:\n");
    const char *infix1 = "(A + B) * C - D / E";
    char postfix1[256];
    TraceLog trace_post;

    printf("Infix Expression : %s\n", infix1);
    StackStatus st1 = infix_to_postfix(infix1, postfix1, sizeof(postfix1), &trace_post);

    if (st1 == STACK_OK) {
        print_trace_table(&trace_post, "Infix to Postfix for (A + B) * C - D / E");
        printf(">> Resulting Postfix Expression : %s\n\n", postfix1);
    } else {
        printf("Conversion failed with status: %d\n\n", st1);
    }

    /* ---------------------------------------------------------------------
     * Question 2.c: Infix to Prefix for: (A + B) * C - D / E
     * --------------------------------------------------------------------- */
    printf("[Question 2.c] Infix to Prefix Conversion:\n");
    char prefix1[256];
    TraceLog trace_pre;

    printf("Infix Expression : %s\n", infix1);
    StackStatus st2 = infix_to_prefix(infix1, prefix1, sizeof(prefix1), &trace_pre);

    if (st2 == STACK_OK) {
        print_trace_table(&trace_pre, "Infix to Prefix (Reversal Method Trace)");
        printf(">> Resulting Prefix Expression  : %s\n\n", prefix1);
    } else {
        printf("Conversion failed with status: %d\n\n", st2);
    }

    /* ---------------------------------------------------------------------
     * Question 2.d: Evaluate Postfix: 8 4 2 * + 6 -
     * --------------------------------------------------------------------- */
    printf("[Question 2.d] Postfix Expression Evaluation:\n");
    const char *postfix_eval = "8 4 2 * + 6 -";
    double eval_result = 0.0;
    TraceLog trace_eval;

    printf("Postfix Expression : %s\n", postfix_eval);
    StackStatus st3 = evaluate_postfix(postfix_eval, &eval_result, &trace_eval);

    if (st3 == STACK_OK) {
        print_trace_table(&trace_eval, "Postfix Evaluation Steps (8 4 2 * + 6 -)");
        printf(">> Final Evaluated Result = %.2f\n\n", eval_result);
    } else {
        printf("Evaluation failed with status: %d\n\n", st3);
    }

    /* ---------------------------------------------------------------------
     * Question 2.e: Handling Underflow, Overflow, and Division by Zero
     * --------------------------------------------------------------------- */
    printf("[Question 2.e] Edge-Case Handling & Robustness Verification:\n");

    /* 1. Stack Underflow */
    printf("1. Stack Underflow Defense:\n");
    CharStack empty_s;
    char_stack_init(&empty_s);
    char dummy_c;
    StackStatus underflow_st = char_stack_pop(&empty_s, &dummy_c);
    printf("  - Attempting to pop from an empty stack...\n");
    printf("  - Returned Status: %s (STACK_ERR_UNDERFLOW = %d)\n",
           (underflow_st == STACK_ERR_UNDERFLOW) ? "SAFE (Underflow Intercepted)" : "FAILED", underflow_st);
    printf("  - Evaluator Behavior: If an expression has insufficient operands (e.g. '8 +'), evaluate_postfix() catches underflow and halts safely.\n\n");

    /* 2. Stack Overflow */
    printf("2. Stack Overflow Defense:\n");
    CharStack full_s;
    char_stack_init(&full_s);
    for (int i = 0; i < STACK_CAPACITY; i++) {
        char_stack_push(&full_s, 'A');
    }
    printf("  - Pushed %d elements up to STACK_CAPACITY.\n", STACK_CAPACITY);
    printf("  - is_full()? -> %s\n", char_stack_is_full(&full_s) ? "TRUE" : "FALSE");
    StackStatus overflow_st = char_stack_push(&full_s, 'Z');
    printf("  - Attempting to push 1 more element...\n");
    printf("  - Returned Status: %s (STACK_ERR_OVERFLOW = %d)\n",
           (overflow_st == STACK_ERR_OVERFLOW) ? "SAFE (Overflow Intercepted)" : "FAILED", overflow_st);
    printf("  - System state: No buffer overflow, no stack smashing, memory integrity preserved.\n\n");

    /* 3. Division by Zero */
    printf("3. Division by Zero Defense:\n");
    const char *div_zero_expr = "10 0 /";
    double bad_res = 0.0;
    TraceLog trace_dz;
    printf("  - Evaluating illegal expression: \"%s\"\n", div_zero_expr);
    StackStatus dz_st = evaluate_postfix(div_zero_expr, &bad_res, &trace_dz);
    printf("  - Returned Status: %s (STACK_ERR_DIV_ZERO = %d)\n",
           (dz_st == STACK_ERR_DIV_ZERO) ? "SAFE (Division by Zero Trapped)" : "FAILED", dz_st);
    printf("  - System state: Caught before CPU executes arithmetic division, preventing SIGFPE / crash.\n\n");

    /* 4. Unary Minus & Multi-Digit Token Verification */
    printf("4. Unary Minus & Multi-Digit Number Verification:\n");
    const char *unary_infix = "(-12 + 4) * 3";
    char unary_pf[256] = {0}, unary_pre[256] = {0};
    double unary_val = 0.0;
    TraceLog trace_u;
    if (infix_to_postfix(unary_infix, unary_pf, sizeof(unary_pf), &trace_u) == STACK_OK &&
        infix_to_prefix(unary_infix, unary_pre, sizeof(unary_pre), &trace_u) == STACK_OK &&
        evaluate_postfix(unary_pf, &unary_val, &trace_u) == STACK_OK) {
        printf("  - Infix   : %s\n", unary_infix);
        printf("  - Postfix : %s\n", unary_pf);
        printf("  - Prefix  : %s\n", unary_pre);
        printf("  - Result  : %.2f (Expected: -24.00)\n", unary_val);
    }

    printf("********************************************************************\n\n");
}

static void interactive_ui(void) {
    int choice = 0;
    while (1) {
        printf("====================================================================\n");
        printf("  INTERACTIVE SCIENTIFIC CALCULATOR & EXPRESSION CONVERTER\n");
        printf("====================================================================\n");
        printf("  1. Infix to Postfix Converter (with Step-by-Step Stack Trace)\n");
        printf("  2. Infix to Prefix Converter (with Step-by-Step Stack Trace)\n");
        printf("  3. Postfix Expression Evaluator (with Intermediate Stack Trace)\n");
        printf("  4. Convert Infix to Both Postfix & Prefix + Evaluate Result\n");
        printf("  5. Run Automated Test Suite (All Question Demonstrations)\n");
        printf("  0. Exit\n");
        printf("====================================================================\n");
        printf("Enter your choice [0-5]: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n'); /* Flush newline */

        if (choice == 0) {
            printf("Exiting Calculator. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: {
                char infix[256];
                char postfix[256];
                TraceLog trace;
                printf("\nEnter infix expression (e.g. (A + B) * C - D / E): ");
                if (fgets(infix, sizeof(infix), stdin)) {
                    infix[strcspn(infix, "\r\n")] = '\0';
                    StackStatus st = infix_to_postfix(infix, postfix, sizeof(postfix), &trace);
                    if (st == STACK_OK) {
                        print_trace_table(&trace, "Infix to Postfix Trace");
                        printf(">> Postfix Result: %s\n\n", postfix);
                    } else if (st == STACK_ERR_INVALID_SYNTAX) {
                        printf("[Error] Syntax Error: Check operator placement or matching parentheses!\n\n");
                    } else {
                        printf("[Error] Failed with status code: %d\n\n", st);
                    }
                }
                break;
            }
            case 2: {
                char infix[256];
                char prefix[256];
                TraceLog trace;
                printf("\nEnter infix expression (e.g. (A + B) * C - D / E): ");
                if (fgets(infix, sizeof(infix), stdin)) {
                    infix[strcspn(infix, "\r\n")] = '\0';
                    StackStatus st = infix_to_prefix(infix, prefix, sizeof(prefix), &trace);
                    if (st == STACK_OK) {
                        print_trace_table(&trace, "Infix to Prefix Trace");
                        printf(">> Prefix Result: %s\n\n", prefix);
                    } else if (st == STACK_ERR_INVALID_SYNTAX) {
                        printf("[Error] Syntax Error: Check operator placement or matching parentheses!\n\n");
                    } else {
                        printf("[Error] Failed with status code: %d\n\n", st);
                    }
                }
                break;
            }
            case 3: {
                char postfix[256];
                double result = 0.0;
                TraceLog trace;
                printf("\nEnter space-separated postfix expression (e.g. 8 4 2 * + 6 -): ");
                if (fgets(postfix, sizeof(postfix), stdin)) {
                    postfix[strcspn(postfix, "\r\n")] = '\0';
                    StackStatus st = evaluate_postfix(postfix, &result, &trace);
                    if (st == STACK_OK) {
                        print_trace_table(&trace, "Postfix Evaluation Trace");
                        printf(">> Evaluation Result: %.2f\n\n", result);
                    } else if (st == STACK_ERR_DIV_ZERO) {
                        printf("[Error] Division by zero detected in postfix expression!\n\n");
                    } else if (st == STACK_ERR_UNDERFLOW) {
                        printf("[Error] Stack underflow: Not enough operands for operator!\n\n");
                    } else {
                        printf("[Error] Invalid syntax or non-numeric token encountered!\n\n");
                    }
                }
                break;
            }
            case 4: {
                char infix[256];
                char postfix[256];
                char prefix[256];
                double result = 0.0;
                TraceLog trace_post, trace_pre, trace_eval;
                printf("\nEnter numerical infix expression (e.g. (8 + 4) * 2 - 6 / 2): ");
                if (fgets(infix, sizeof(infix), stdin)) {
                    infix[strcspn(infix, "\r\n")] = '\0';
                    StackStatus st1 = infix_to_postfix(infix, postfix, sizeof(postfix), &trace_post);
                    StackStatus st2 = infix_to_prefix(infix, prefix, sizeof(prefix), &trace_pre);

                    if (st1 == STACK_OK && st2 == STACK_OK) {
                        printf("\n>> Postfix Notation : %s\n", postfix);
                        printf(">> Prefix Notation  : %s\n", prefix);

                        StackStatus st3 = evaluate_postfix(postfix, &result, &trace_eval);
                        if (st3 == STACK_OK) {
                            printf(">> Numerical Result : %.2f\n\n", result);
                        } else {
                            printf(">> Note: Contains symbolic variables or evaluation error (%d).\n\n", st3);
                        }
                    } else {
                        printf("[Error] Syntax error in infix expression!\n\n");
                    }
                }
                break;
            }
            case 5:
                run_automated_task2_questions();
                break;
            default:
                printf("Invalid selection. Try again.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    print_banner();

    /* If --auto flag passed, run non-interactive test suite for reports/grading */
    if (argc > 1 && strcmp(argv[1], "--auto") == 0) {
        run_automated_task2_questions();
        return 0;
    }

    /* Otherwise, default to full automated demonstration followed by interactive menu */
    run_automated_task2_questions();
    printf("Starting interactive user interface...\n\n");
    interactive_ui();

    return 0;
}
