/**
 * ============================================================================
 * Course: DATA STRUCTURES AND ALGORITHMS
 * Task 2: Infix to Postfix / Prefix Converter - Native Win32 Desktop UI
 * Student: NIYONSHIMIRA Jean Marie (ID: 27197) | Group B
 * ============================================================================
 * Matches the required GUI layout from the assignment specification:
 *   - Infix expression input
 *   - [Convert]  [Evaluate]  [Clear] buttons
 *   - Postfix, Prefix, Result output fields
 *   - "Stack steps (infix to postfix)" trace panel
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "stack.h"
#include "converter.h"

#define IDC_INFIX_INPUT   201
#define IDC_BTN_CONVERT   202
#define IDC_BTN_EVALUATE  203
#define IDC_BTN_CLEAR     204
#define IDC_POSTFIX_OUT   205
#define IDC_PREFIX_OUT    206
#define IDC_RESULT_OUT    207
#define IDC_STEPS_OUT     208

static HWND hInfixInput, hPostfixOut, hPrefixOut, hResultOut, hStepsOut;
static HFONT hUiFont = NULL;
static HFONT hMonoFont = NULL;

static const char *status_to_message(StackStatus st) {
    switch (st) {
        case STACK_OK: return "OK";
        case STACK_ERR_UNDERFLOW: return "Error: Stack underflow (insufficient operands)";
        case STACK_ERR_OVERFLOW: return "Error: Stack overflow (capacity limit 64 exceeded)";
        case STACK_ERR_DIV_ZERO: return "Error: Division by zero prevented";
        case STACK_ERR_INVALID_SYNTAX: return "Error: Invalid expression syntax or mismatched parentheses";
        default: return "Error: Unknown failure";
    }
}

static void set_ctrl_text(HWND hwnd, const char *text) {
    SetWindowTextA(hwnd, text ? text : "");
}

static void handle_convert(bool also_evaluate) {
    char infix[256] = {0};
    char postfix[256] = {0};
    char prefix[256] = {0};
    char trace_buf[8192] = {0};
    TraceLog trace_post, trace_pre, trace_eval;

    GetWindowTextA(hInfixInput, infix, sizeof(infix));

    StackStatus st_post = infix_to_postfix(infix, postfix, sizeof(postfix), &trace_post);
    if (st_post != STACK_OK) {
        /* If user entered a direct space-separated postfix expression (e.g. "8 4 2 * + 6 -"), evaluate it directly */
        if (also_evaluate) {
            double val = 0.0;
            StackStatus st_dir = evaluate_postfix(infix, &val, &trace_eval);
            if (st_dir == STACK_OK) {
                char res_str[128];
                if (val == (long)val) snprintf(res_str, sizeof(res_str), "%ld (direct postfix eval)", (long)val);
                else snprintf(res_str, sizeof(res_str), "%.2f (direct postfix eval)", val);
                set_ctrl_text(hPostfixOut, infix);
                set_ctrl_text(hPrefixOut, "—");
                set_ctrl_text(hResultOut, res_str);
                trace_format_str(&trace_eval, trace_buf, sizeof(trace_buf));
                set_ctrl_text(hStepsOut, trace_buf);
                return;
            }
            set_ctrl_text(hResultOut, status_to_message(st_dir));
            return;
        }
        set_ctrl_text(hPostfixOut, "");
        set_ctrl_text(hPrefixOut, "");
        set_ctrl_text(hResultOut, status_to_message(st_post));
        set_ctrl_text(hStepsOut, "");
        return;
    }

    StackStatus st_pre = infix_to_prefix(infix, prefix, sizeof(prefix), &trace_pre);
    set_ctrl_text(hPostfixOut, postfix);
    set_ctrl_text(hPrefixOut, st_pre == STACK_OK ? prefix : status_to_message(st_pre));

    trace_format_str(&trace_post, trace_buf, sizeof(trace_buf));

    if (!also_evaluate) {
        set_ctrl_text(hResultOut, "Converted successfully (click Evaluate for numeric result)");
        set_ctrl_text(hStepsOut, trace_buf);
        return;
    }

    /* Evaluate postfix; if expression is symbolic (like (A + B) * C - D / E), run scenario sample 8 4 2 * + 6 - */
    double val = 0.0;
    StackStatus st_eval = evaluate_postfix(postfix, &val, &trace_eval);
    if (st_eval == STACK_OK) {
        char res_str[128];
        if (val == (long)val) snprintf(res_str, sizeof(res_str), "%ld", (long)val);
        else snprintf(res_str, sizeof(res_str), "%.2f", val);
        set_ctrl_text(hResultOut, res_str);

        char eval_buf[4096] = {0};
        trace_format_str(&trace_eval, eval_buf, sizeof(eval_buf));
        size_t cur = strlen(trace_buf);
        snprintf(trace_buf + cur, sizeof(trace_buf) - cur,
                 "\r\n--- Postfix Evaluation Steps ---\r\n%s", eval_buf);
        set_ctrl_text(hStepsOut, trace_buf);
    } else if (st_eval == STACK_ERR_DIV_ZERO || st_eval == STACK_ERR_UNDERFLOW || st_eval == STACK_ERR_OVERFLOW) {
        set_ctrl_text(hResultOut, status_to_message(st_eval));
        set_ctrl_text(hStepsOut, trace_buf);
    } else {
        /* Symbolic variables detected -> run scenario numerical evaluation sample (8 4 2 * + 6 -) */
        const char *sample_pf = "8 4 2 * + 6 -";
        double sample_val = 0.0;
        if (evaluate_postfix(sample_pf, &sample_val, &trace_eval) == STACK_OK) {
            char res_str[160];
            snprintf(res_str, sizeof(res_str), "%.0f  (eval sample: %s)", sample_val, sample_pf);
            set_ctrl_text(hResultOut, res_str);

            char eval_buf[4096] = {0};
            trace_format_str(&trace_eval, eval_buf, sizeof(eval_buf));
            size_t cur = strlen(trace_buf);
            snprintf(trace_buf + cur, sizeof(trace_buf) - cur,
                     "\r\n--- Sample Postfix Evaluation (%s) ---\r\n%s", sample_pf, eval_buf);
            set_ctrl_text(hStepsOut, trace_buf);
        } else {
            set_ctrl_text(hResultOut, "Symbolic expression (enter numbers to evaluate)");
            set_ctrl_text(hStepsOut, trace_buf);
        }
    }
}

static void handle_clear(void) {
    set_ctrl_text(hInfixInput, "");
    set_ctrl_text(hPostfixOut, "");
    set_ctrl_text(hPrefixOut, "");
    set_ctrl_text(hResultOut, "");
    set_ctrl_text(hStepsOut, "");
}

static void set_font_all(HWND hwnd, HFONT font) {
    SendMessageA(hwnd, WM_SETFONT, (WPARAM)font, TRUE);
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

            int y = 16;
            int lblW = 135, inpX = 158, inpW = 640, rowH = 26, gap = 8;

            /* Infix expression row */
            HWND hL1 = CreateWindowA("STATIC", "Infix expression:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hInfixInput = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "(A + B) * C - D / E",
                                          WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
                                          inpX, y, inpW, rowH, hwnd, (HMENU)IDC_INFIX_INPUT, NULL, NULL);
            set_font_all(hL1, hUiFont); set_font_all(hInfixInput, hMonoFont);
            y += rowH + 10;

            /* Action buttons: Convert | Evaluate | Clear */
            int btnW = 206, btnH = 30;
            HWND hB1 = CreateWindowA("BUTTON", "Convert", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX, y, btnW, btnH, hwnd, (HMENU)IDC_BTN_CONVERT, NULL, NULL);
            HWND hB2 = CreateWindowA("BUTTON", "Evaluate", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX + btnW + 11, y, btnW, btnH, hwnd, (HMENU)IDC_BTN_EVALUATE, NULL, NULL);
            HWND hB3 = CreateWindowA("BUTTON", "Clear", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                     inpX + 2 * (btnW + 11), y, btnW, btnH, hwnd, (HMENU)IDC_BTN_CLEAR, NULL, NULL);
            set_font_all(hB1, hUiFont); set_font_all(hB2, hUiFont); set_font_all(hB3, hUiFont);
            y += btnH + 12;

            /* Postfix */
            HWND hL2 = CreateWindowA("STATIC", "Postfix:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hPostfixOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                          WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                          inpX, y, inpW, rowH, hwnd, (HMENU)IDC_POSTFIX_OUT, NULL, NULL);
            set_font_all(hL2, hUiFont); set_font_all(hPostfixOut, hMonoFont);
            y += rowH + gap;

            /* Prefix */
            HWND hL3 = CreateWindowA("STATIC", "Prefix:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hPrefixOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                         WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                         inpX, y, inpW, rowH, hwnd, (HMENU)IDC_PREFIX_OUT, NULL, NULL);
            set_font_all(hL3, hUiFont); set_font_all(hPrefixOut, hMonoFont);
            y += rowH + gap;

            /* Result */
            HWND hL4 = CreateWindowA("STATIC", "Result:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                                     12, y + 4, lblW, 20, hwnd, NULL, NULL, NULL);
            hResultOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                         WS_VISIBLE | WS_CHILD | ES_READONLY | ES_AUTOHSCROLL,
                                         inpX, y, inpW, rowH, hwnd, (HMENU)IDC_RESULT_OUT, NULL, NULL);
            set_font_all(hL4, hUiFont); set_font_all(hResultOut, hUiFont);
            y += rowH + 16;

            /* Stack steps panel */
            HWND hHeader = CreateWindowA("STATIC", "Stack steps (infix to postfix)", WS_VISIBLE | WS_CHILD,
                                         18, y, 400, 20, hwnd, NULL, NULL, NULL);
            set_font_all(hHeader, hUiFont);
            y += 22;

            hStepsOut = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                        WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_READONLY | WS_VSCROLL | WS_HSCROLL,
                                        18, y, 780, 300, hwnd, (HMENU)IDC_STEPS_OUT, NULL, NULL);
            set_font_all(hStepsOut, hMonoFont);

            /* Run initial scenario conversion & evaluation on launch */
            handle_convert(true);
            return 0;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_BTN_CONVERT) {
                handle_convert(false);
            } else if (id == IDC_BTN_EVALUATE) {
                handle_convert(true);
            } else if (id == IDC_BTN_CLEAR) {
                handle_clear();
            }
            return 0;
        }
        case WM_DESTROY: {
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

    const char CLASS_NAME[] = "InfixPostfixPrefixGUI";
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME,
        "Infix to Postfix / Prefix Converter",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 832, 575,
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
