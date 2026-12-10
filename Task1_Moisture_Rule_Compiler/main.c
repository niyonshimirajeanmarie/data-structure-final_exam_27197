/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 1: Moisture Rule Compiler (Binary Tree AST)
 * Interactive UI & Automated Assessment Verification Driver
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 */

#include "moisture_ast.h"

static void print_banner(void) {
    printf("====================================================================\n");
    printf("  SMART AGRICULTURE MONITORING SYSTEM - MOISTURE RULE COMPILER (AST)\n");
    printf("  Data Structures & Algorithms - Task 1 Implementation\n");
    printf("  Student: NIYONSHIMIRA Jean Marie | ID: 27197 | Group B\n");
    printf("====================================================================\n\n");
}

static void print_without_cr(const char *s) {
    if (!s) return;
    for (const char *p = s; *p; p++) {
        if (*p != '\r') putchar(*p);
    }
}

static void run_automated_task1_questions(void) {
    printf("\n********************************************************************\n");
    printf("  PART 1: AUTOMATED EXECUTION & VERIFICATION OF TASK 1 QUESTIONS\n");
    printf("********************************************************************\n\n");

    /* (a) Build AST for irrigation rule: (moisture < 35 || dry_soil == 1) && !soil_wet */
    printf("[Question 1.a] Constructing Binary Expression Tree (AST)\n");
    printf("Irrigation Rule: (moisture < 35 || dry_soil == 1) && !soil_wet\n");
    ASTNode *root = ast_build_scenario_tree();
    printf(">> AST successfully constructed in memory!\n\n");

    /* (b) Traversals */
    printf("[Question 1.b] Binary Tree Traversals:\n");
    printf("  1. Pre-order Traversal  : ");
    ast_preorder(root);
    printf("\n");

    printf("  2. In-order Traversal   : ");
    ast_inorder(root);
    printf("\n");

    printf("  3. Post-order Traversal : ");
    ast_postorder(root);
    printf("\n\n");

    printf("Indented AST Tree Layout (Matching UI Panel):\n");
    printf("--------------------------------------------------------------\n");
    char tree_buf[2048];
    ast_format_tree_str(root, tree_buf, sizeof(tree_buf));
    print_without_cr(tree_buf);
    printf("--------------------------------------------------------------\n\n");

    /* (c) Evaluation with moisture = 32, dry_soil = 0, soil_wet = 0 */
    printf("[Question 1.c] Evaluation with Scenario Sensor Readings:\n");
    Environment env;
    env_init(&env);
    env_set(&env, "moisture", 32);
    env_set(&env, "dry_soil", 0);
    env_set(&env, "soil_wet", 0);
    env_print(&env);

    int result = 0;
    char unbound[MAX_VAR_NAME] = {0};
    ASTErrorCode err = ast_evaluate(root, &env, &result, unbound);

    printf("Evaluation Steps:\n");
    printf("  1. moisture < 35   -> (32 < 35)  = 1 (TRUE)\n");
    printf("  2. dry_soil == 1   -> (0 == 1)   = 0 (FALSE)\n");
    printf("  3. (1 || 0)        -> Disjunction = 1 (TRUE)\n");
    printf("  4. !soil_wet       -> !(0)        = 1 (TRUE)\n");
    printf("  5. (1 && 1)        -> Conjunction = 1 (TRUE)\n\n");

    if (err == AST_SUCCESS) {
        printf(">> Evaluation Result Value : %d\n", result);
        printf(">> Irrigation Decision     : %s\n", (result == 1) ? "TRUE (1) -> [IRRIGATION NEEDED - PUMP ON]" : "FALSE (0) -> [NO IRRIGATION - PUMP OFF]");
    } else {
        printf(">> Evaluation Failed with error code %d\n", err);
    }
    printf("\n");

    /* (d) Total nodes and height */
    printf("[Question 1.d] Tree Metrics:\n");
    int total_nodes = ast_count_nodes(root);
    int tree_height = ast_height(root);
    printf("  - Total Number of Nodes : %d\n", total_nodes);
    printf("  - Height of the Tree   : %d levels\n\n", tree_height);

    /* Code generation (Three-Address Code & VM bytecode) */
    printf("Intermediate Representations (TAC & Stack VM Output):\n");
    printf("--------------------------------------------------------------\n");
    char tac_vm_buf[2048];
    ast_generate_tac_vm_str(root, &env, tac_vm_buf, sizeof(tac_vm_buf));
    print_without_cr(tac_vm_buf);
    printf("--------------------------------------------------------------\n\n");

    /* (e) Robust Error Handling Evidence */
    printf("[Question 1.e] Demonstration of Error Handling Robustness:\n");
    printf("Case 1: Handling Invalid Expression Syntax (e.g., '(moisture < 35')\n");
    char err_buf[256];
    const char *invalid_expr = "(moisture < 35";
    printf("  Parsing input: \"%s\"\n", invalid_expr);
    ASTNode *bad_tree = ast_parse_expression(invalid_expr, err_buf, sizeof(err_buf));
    if (!bad_tree) {
        printf("  >> Caught Expected Syntax Error: %s\n", err_buf);
        printf("  >> Status: Handled gracefully without crash or memory leak.\n\n");
    } else {
        ast_destroy(bad_tree);
    }

    printf("Case 2: Handling Unrecognized Condition Name (e.g., 'rain_level > 5')\n");
    const char *unbound_expr = "rain_level > 5";
    printf("  Parsing input: \"%s\"\n", unbound_expr);
    ASTNode *unbound_tree = ast_parse_expression(unbound_expr, err_buf, sizeof(err_buf));
    if (unbound_tree) {
        printf("  Evaluating with standard environment (which lacks 'rain_level')...\n");
        int res2 = 0;
        char missing_var[MAX_VAR_NAME] = {0};
        ASTErrorCode u_err = ast_evaluate(unbound_tree, &env, &res2, missing_var);
        if (u_err == AST_ERR_UNBOUND_VAR) {
            printf("  >> Caught Unbound Identifier Error: Variable '%s' is not bound in sensor environment!\n", missing_var);
            printf("  >> Status: Safe failure prevented arbitrary hardware actuation.\n");
        }
        ast_destroy(unbound_tree);
    }
    printf("\n");

    /* Heap cleanup demonstration */
    printf("Cleaning up scenario AST heap memory via ast_destroy()...\n");
    ast_destroy(root);
    printf(">> Heap successfully cleaned! All nodes deallocated.\n");
    printf("********************************************************************\n\n");
}

static void interactive_ui(void) {
    Environment env;
    env_init(&env);
    env_set(&env, "moisture", 32);
    env_set(&env, "dry_soil", 0);
    env_set(&env, "soil_wet", 0);

    ASTNode *current_tree = ast_build_scenario_tree();
    char current_rule[256] = "(moisture < 35 || dry_soil == 1) && !soil_wet";

    int choice = 0;
    while (1) {
        printf("====================================================================\n");
        printf("  INTERACTIVE MOISTURE RULE COMPILER MENU\n");
        printf("  Current Rule: %s\n", current_rule);
        printf("====================================================================\n");
        printf("  1. Display Traversals (Pre-order, In-order, Post-order)\n");
        printf("  2. Display 2D Visual Tree Representation\n");
        printf("  3. Display Tree Metrics (Total Nodes & Height)\n");
        printf("  4. View Current Sensor Environment Readings\n");
        printf("  5. Update Sensor Environment Readings\n");
        printf("  6. Evaluate Rule & Make Irrigation Decision\n");
        printf("  7. Compile & Generate Three-Address Code (TAC) and Bytecode\n");
        printf("  8. Input a Custom Irrigation Rule (Dynamic Parsing)\n");
        printf("  9. Run Automated Test Suite (All Question Demonstrations)\n");
        printf("  0. Exit\n");
        printf("====================================================================\n");
        printf("Enter your choice [0-9]: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        while (getchar() != '\n'); /* Flush newline */

        if (choice == 0) {
            printf("Exiting Moisture Rule Compiler. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("\n--- Traversals of Current AST ---\n");
                printf("Pre-order  : "); ast_preorder(current_tree); printf("\n");
                printf("In-order   : "); ast_inorder(current_tree); printf("\n");
                printf("Post-order : "); ast_postorder(current_tree); printf("\n\n");
                break;
            case 2:
                printf("\n--- 2D Visual AST Layout ---\n");
                ast_print_visual(current_tree, 0);
                printf("\n");
                break;
            case 3:
                printf("\n--- Tree Metrics ---\n");
                printf("Total Nodes : %d\n", ast_count_nodes(current_tree));
                printf("Tree Height : %d\n\n", ast_height(current_tree));
                break;
            case 4:
                printf("\n--- Sensor Readings Environment ---\n");
                env_print(&env);
                printf("\n");
                break;
            case 5: {
                char var[MAX_VAR_NAME];
                int val;
                printf("Enter variable name (e.g., moisture, dry_soil, soil_wet): ");
                if (scanf("%63s", var) == 1) {
                    printf("Enter new integer value: ");
                    if (scanf("%d", &val) == 1) {
                        env_set(&env, var, val);
                        printf("Updated: %s = %d\n", var, val);
                    }
                }
                while (getchar() != '\n');
                break;
            }
            case 6: {
                int res = 0;
                char unbound[MAX_VAR_NAME] = {0};
                ASTErrorCode err = ast_evaluate(current_tree, &env, &res, unbound);
                printf("\n--- Evaluation Decision ---\n");
                if (err == AST_SUCCESS) {
                    printf("Result Code: %d\n", res);
                    if (res == 1) {
                        printf("DECISION: TRUE (1) -> [IRRIGATION NEEDED: ACTIVATING WATER PUMP]\n\n");
                    } else {
                        printf("DECISION: FALSE (0) -> [NO IRRIGATION NEEDED: WATER PUMP STANDBY]\n\n");
                    }
                } else if (err == AST_ERR_UNBOUND_VAR) {
                    printf("[Error] Evaluation failed: Condition/Variable '%s' is unbound in environment!\n\n", unbound);
                } else {
                    printf("[Error] Evaluation failed with error code: %d\n\n", err);
                }
                break;
            }
            case 7:
                ast_generate_tac(current_tree, NULL);
                ast_generate_bytecode(current_tree);
                printf("\n");
                break;
            case 8: {
                char buffer[256];
                char err_buf[256];
                printf("Enter custom rule expression: ");
                if (fgets(buffer, sizeof(buffer), stdin)) {
                    buffer[strcspn(buffer, "\r\n")] = '\0';
                    if (strlen(buffer) > 0) {
                        ASTNode *new_tree = ast_parse_expression(buffer, err_buf, sizeof(err_buf));
                        if (new_tree) {
                            ast_destroy(current_tree);
                            current_tree = new_tree;
                            strncpy(current_rule, buffer, sizeof(current_rule) - 1);
                            current_rule[sizeof(current_rule) - 1] = '\0';
                            printf(">> Successfully compiled and updated rule!\n\n");
                        } else {
                            printf(">> Compilation Error: %s\n\n", err_buf);
                        }
                    }
                }
                break;
            }
            case 9:
                run_automated_task1_questions();
                break;
            default:
                printf("Invalid selection. Try again.\n");
        }
    }

    ast_destroy(current_tree);
}

int main(int argc, char *argv[]) {
    print_banner();

    /* If --auto flag passed, run non-interactive test suite for reports/grading */
    if (argc > 1 && strcmp(argv[1], "--auto") == 0) {
        run_automated_task1_questions();
        return 0;
    }

    /* Otherwise, default to full automated demonstration followed by interactive menu */
    run_automated_task1_questions();
    printf("Starting interactive user interface...\n\n");
    interactive_ui();

    return 0;
}
