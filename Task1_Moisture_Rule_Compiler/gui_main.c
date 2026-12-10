/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 1: Moisture Rule Compiler (Binary Tree AST) - Native Win32 Desktop UI
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 * Matches the required GUI layout from the assignment specification:
 *   - Moisture Rule input + Values (opt) input
 *   - [Compile AST]  [Evaluate]  [Clear] buttons
 *   - Pre-order, In-order, Post-order, and Result (with Nodes & Height)
 *   - Split panels: "Moisture AST Binary Tree" | "TAC / Stack VM Output"
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "moisture_ast.h"

#define IDC_RULE_INPUT      101
#define IDC_VALUES_INPUT    102
#define IDC_BTN_COMPILE     103
#define IDC_BTN_EVALUATE    104
#define IDC_BTN_CLEAR       105
#define IDC_PREORDER_OUT    106
#define IDC_INORDER_OUT     107
#define IDC_POSTORDER_OUT   108
#define IDC_RESULT_OUT      109
#define IDC_TREE_OUT        110
#define IDC_TAC_VM_OUT      111

static HWND hRuleInput, hValuesInput;
static HWND hPreOut, hInOut, hPostOut, hResultOut;
static HWND hTreeOut, hTacVmOut;
static HFONT hUiFont = NULL;
static HFONT hMonoFont = NULL;
static ASTNode *g_ast = NULL;

static void set_ctrl_text(HWND hwnd, const char *text) {
    SetWindowTextA(hwnd, text ? text : "");
}

static bool compile_current_rule(Environment *out_env) {
    char rule_buf[512] = {0};
    char vals_buf[512] = {0};
    char err_buf[256] = {0};

    GetWindowTextA(hRuleInput, rule_buf, sizeof(rule_buf));
    GetWindowTextA(hValuesInput, vals_buf, sizeof(vals_buf));

    env_init(out_env);
    if (strlen(vals_buf) > 0) {
        if (!env_parse_string(out_env, vals_buf, err_buf, sizeof(err_buf))) {
            set_ctrl_text(hResultOut, err_buf);
            return false;
        }
    }

    if (g_ast) {
        ast_destroy(g_ast);
        g_ast = NULL;
    }

    g_ast = ast_parse_expression(rule_buf, err_buf, sizeof(err_buf));
    if (!g_ast) {
        set_ctrl_text(hPreOut, "");
        set_ctrl_text(hInOut, "");
        set_ctrl_text(hPostOut, "");
        set_ctrl_text(hTreeOut, "");
        set_ctrl_text(hTacVmOut, "");
        set_ctrl_text(hResultOut, err_buf);
        return false;
    }

    char pre[512], in[512], post[512];
    char tree_str[4096], tac_vm_str[4096];

    ast_preorder_str(g_ast, pre, sizeof(pre));
    ast_inorder_str(g_ast, in, sizeof(in));
    ast_postorder_str(g_ast, post, sizeof(post));
    ast_format_tree_str(g_ast, tree_str, sizeof(tree_str));
    ast_generate_tac_vm_str(g_ast, out_env, tac_vm_str, sizeof(tac_vm_str));

    set_ctrl_text(hPreOut, pre);
    set_ctrl_text(hInOut, in);
    set_ctrl_text(hPostOut, post);
    set_ctrl_text(hTreeOut, tree_str);
    set_ctrl_text(hTacVmOut, tac_vm_str);

    char metrics[256];
    snprintf(metrics, sizeof(metrics),
             "AST Compiled Successfully  |  Nodes: %d  |  Height: %d",
             ast_count_nodes(g_ast), ast_height(g_ast));
    set_ctrl_text(hResultOut, metrics);
    return true;
}

static void evaluate_current_rule(void) {
    Environment env;
    if (!compile_current_rule(&env)) {
        return;
    }

    int result = 0;
    char unbound[MAX_VAR_NAME] = {0};
    ASTErrorCode err = ast_evaluate(g_ast, &env, &result, unbound);

    char res_buf[256];
    if (err == AST_SUCCESS) {
        snprintf(res_buf, sizeof(res_buf),
                 "%d (%s) - %s  |  Nodes: %d  |  Height: %d",
                 result,
                 result ? "TRUE" : "FALSE",
                 result ? "IRRIGATION NEEDED" : "NO IRRIGATION",
                 ast_count_nodes(g_ast),
                 ast_height(g_ast));
    } else if (err == AST_ERR_UNBOUND_VAR) {
        snprintf(res_buf, sizeof(res_buf),
                 "Error: Unrecognized/unbound condition '%s' in sensor values",
                 unbound);
    } else {
        snprintf(res_buf, sizeof(res_buf), "Evaluation Error (code %d)", err);
    }
    set_ctrl_text(hResultOut, res_buf);
}

static void clear_all_fields(void) {
    if (g_ast) {
        ast_destroy(g_ast);
        g_ast = NULL;
    }
    set_ctrl_text(hRuleInput, "");
    set_ctrl_text(hValuesInput, "");
    set_ctrl_text(hPreOut, "");
    set_ctrl_text(hInOut, "");
    set_ctrl_text(hPostOut, "");
    set_ctrl_text(hResultOut, "");
    set_ctrl_text(hTreeOut, "");
    set_ctrl_text(hTacVmOut, "");
}

static void set_font_all(HWND parent, HFONT font) {
    SendMessageA(parent, WM_SETFONT, (WPARAM)font, TRUE);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            hUiFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            hMonoFont = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

            int y = 14;
            int lblW = 130, inpX = 152, inpW = 670, rowH = 26, gap = 8;

            /* Moisture Rule row */
            HWND hL1 = CreateWindowA("STATIC", "Moisture Rule:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hRuleInput = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT",
                                         "(moisture < 35 || dry_soil == 1) && !soil_wet",
                                         WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
                                         inpX, y, inpW, rowH, hwnd, (HMENU)IDC_RULE_INPUT, NULL, NULL);
            set_font_all(hL1, hUiFont); set_font_all(hRuleInput, hMonoFont);
            y += rowH + gap;

            /* Values (opt) row */
            HWND hL2 = CreateWindowA("STATIC", "Values (opt):", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hValuesInput = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT",
                                           "moisture=32, dry_soil=0, soil_wet=0",
                                           WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
                                           inpX, y, inpW, rowH, hwnd, (HMENU)IDC_VALUES_INPUT, NULL, NULL);
            set_font_all(hL2, hUiFont); set_font_all(hValuesInput, hMonoFont);
            y += rowH + 10;

            /* Action Buttons: Compile AST | Evaluate | Clear */
            int btnW = 216, btnH = 30;
            HWND hB1 = CreateWindowA("BUTTON", "Compile AST", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX, y, btnW, btnH, hwnd, (HMENU)IDC_BTN_COMPILE, NULL, NULL);
            HWND hB2 = CreateWindowA("BUTTON", "Evaluate", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX + btnW + 11, y, btnW, btnH, hwnd, (HMENU)IDC_BTN_EVALUATE, NULL, NULL);
            HWND hB3 = CreateWindowA("BUTTON", "Clear", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX + 2 * (btnW + 11), y, btnW, btnH, hwnd, (HMENU)IDC_BTN_CLEAR, NULL, NULL);
            set_font_all(hB1, hUiFont); set_font_all(hB2, hUiFont); set_font_all(hB3, hUiFont);
            y += btnH + 10;

            /* Pre-order */
            HWND hL3 = CreateWindowA("STATIC", "Pre-order:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hPreOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                      WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                      inpX, y, inpW, rowH, hwnd, (HMENU)IDC_PREORDER_OUT, NULL, NULL);
            set_font_all(hL3, hUiFont); set_font_all(hPreOut, hMonoFont);
            y += rowH + gap;

            /* In-order */
            HWND hL4 = CreateWindowA("STATIC", "In-order:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hInOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                     WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                     inpX, y, inpW, rowH, hwnd, (HMENU)IDC_INORDER_OUT, NULL, NULL);
            set_font_all(hL4, hUiFont); set_font_all(hInOut, hMonoFont);
            y += rowH + gap;

            /* Post-order */
            HWND hL5 = CreateWindowA("STATIC", "Post-order:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hPostOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                       WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                       inpX, y, inpW, rowH, hwnd, (HMENU)IDC_POSTORDER_OUT, NULL, NULL);
            set_font_all(hL5, hUiFont); set_font_all(hPostOut, hMonoFont);
            y += rowH + gap;

            /* Result */
            HWND hL6 = CreateWindowA("STATIC", "Result:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hResultOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                         WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                         inpX, y, inpW, rowH, hwnd, (HMENU)IDC_RESULT_OUT, NULL, NULL);
            set_font_all(hL6, hUiFont); set_font_all(hResultOut, hUiFont);
            y += rowH + 14;

            /* Split bottom panels: Moisture AST Binary Tree | TAC / Stack VM Output */
            int panelW = 398, panelH = 290;
            HWND hH1 = CreateWindowA("STATIC", "Moisture AST Binary Tree", WS_VISIBLE | WS_CHILD,
                                     16, y, panelW, 20, hwnd, NULL, NULL, NULL);
            HWND hH2 = CreateWindowA("STATIC", "TAC / Stack VM Output", WS_VISIBLE | WS_CHILD,
                                     24 + panelW, y, panelW, 20, hwnd, NULL, NULL, NULL);
            set_font_all(hH1, hUiFont); set_font_all(hH2, hUiFont);
            y += 22;

            hTreeOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                       WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_READONLY | WS_VSCROLL | WS_HSCROLL,
                                       16, y, panelW, panelH, hwnd, (HMENU)IDC_TREE_OUT, NULL, NULL);
            hTacVmOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                        WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_READONLY | WS_VSCROLL | WS_HSCROLL,
                                        24 + panelW, y, panelW, panelH, hwnd, (HMENU)IDC_TAC_VM_OUT, NULL, NULL);
            set_font_all(hTreeOut, hMonoFont);
            set_font_all(hTacVmOut, hMonoFont);

            /* Auto-evaluate the assignment scenario on launch */
            evaluate_current_rule();
            return 0;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_BTN_COMPILE) {
                Environment env;
                compile_current_rule(&env);
            } else if (id == IDC_BTN_EVALUATE) {
                evaluate_current_rule();
            } else if (id == IDC_BTN_CLEAR) {
                clear_all_fields();
            }
            return 0;
        }
        case WM_DESTROY: {
            if (g_ast) {
                ast_destroy(g_ast);
                g_ast = NULL;
            }
            if (hUiFont) DeleteObject(hUiFont);
            if (hMonoFont) DeleteObject(hMonoFont);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    const char CLASS_NAME[] = "MoistureRuleCompilerGUI";
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME,
        "Moisture Rule Compiler (Binary Tree AST)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 856, 610,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) return 0;
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {0};
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
