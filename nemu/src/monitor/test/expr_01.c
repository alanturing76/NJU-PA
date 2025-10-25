#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <stdarg.h>
#include <stdbool.h>

// === 手动定义 NEMU 常用类型和函数 ===
typedef unsigned long word_t;

__attribute__((noreturn))
void panic(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    exit(1);
}

// === 表达式求值器核心代码 ===
/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/


#define ARRLEN(arr) (sizeof(arr) / sizeof(arr[0]))
#define NR_REGEX (ARRLEN(rules))

#define MAX_TOKENS 256

enum {
    TK_ADD,
    TK_MINUS,
    TK_MUL,
    TK_DIV,
    TK_LPAREN,
    TK_RPAREN,
    TK_NOTYPE,
    TK_DEC,
};

typedef struct {
    int type;
    char str[32];
} Token;

// Target !!!
Token tokens[MAX_TOKENS];
int nr_token = 0;

// Posix Regex
struct rule {
    const char *regex;
    int token_type;
} rules[] = {
    {"[0-9]+", TK_DEC},
    {"\\+", TK_ADD},
    {"\\-", TK_MINUS},
    {"\\*", TK_MUL},
    {"/", TK_DIV},
    {"\\(", TK_LPAREN},
    {"\\)", TK_RPAREN},
    {"[ \t\n]+", TK_NOTYPE},
};

#define NR_RULES (ARRLEN(rules))
static regex_t re[NR_RULES];

void compile_regex(void) {
    for (int i = 0; i < NR_RULES; i++) {
        int ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
        if (ret != 0) {
            char buf[128];
            regerror(ret, &re[i], buf, sizeof(buf));
            fprintf(stderr, "regex compile failed: %s\n", buf);
            exit(1);
        }
    }
}

int make_token(char *input) {
    int offset = 0;
    nr_token = 0;

    while (input[offset] != '\0') {
        bool matched = false;
        for (int i = 0; i < NR_REGEX; i++) {
            regmatch_t pmatch;
            if (regexec(&re[i], input + offset, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
                matched = true;
                int len = pmatch.rm_eo - pmatch.rm_so;
                char *start = input + offset;

                if (rules[i].token_type == TK_NOTYPE) {
                    offset += len;
                    break;
                }

                if (nr_token >= MAX_TOKENS) return -1;

                tokens[nr_token].type = rules[i].token_type;
                if (rules[i].token_type == TK_DEC) {
                    if (len >= 32) return -1;
                    strncpy(tokens[nr_token].str, start, len);
                    tokens[nr_token].str[len] = '\0';
                } else if (rules[i].token_type == TK_ADD) {
                    tokens[nr_token].str[0] = '+';
                    tokens[nr_token].str[1] = '\0';
                } else if (rules[i].token_type == TK_MINUS) {
                    tokens[nr_token].str[0] = '-';
                    tokens[nr_token].str[1] = '\0';
                } else if (rules[i].token_type == TK_MUL) {
                    tokens[nr_token].str[0] = '*';
                    tokens[nr_token].str[1] = '\0';
                } else if (rules[i].token_type == TK_LPAREN) {
                    tokens[nr_token].str[0] = '(';
                    tokens[nr_token].str[1] = '\0';
                } else if (rules[i].token_type == TK_RPAREN) {
                    tokens[nr_token].str[0] = ')';
                    tokens[nr_token].str[1] = '\0';
                }
                nr_token++;
                offset += len;
                break;
            }
        }
        if (!matched) return -1;
    }
}

void print_tokens(void) {
    printf("Tokens (%d total):\n", nr_token);
    for (int i = 0; i < nr_token; i++) {
        const char *name = "UNKNOWN";
        switch (tokens[i].type) {
            case TK_DEC:    name = "DEC";   break;
            case TK_ADD:    name = "ADD";   break;
            case TK_MINUS:  name = "MINUS"; break;
            case TK_MUL:    name = "MUL";   break;
            case TK_DIV:    name = "DIV";   break;
            case TK_LPAREN: name = "LPAREN";break;
            case TK_RPAREN: name = "RPAREN";break;
        }
        printf(" [%02d] %s '%s'\n", i, name, tokens[i].str);
    }
}

#define ll long long
typedef struct stack {
    ll arr[32];
    int top;
} my_stack;

bool is_empty(my_stack *s) {
    return s->top == -1;
}

void push(my_stack *s, ll val) {
    s->arr[++(s->top)] = val;
}

void pop(my_stack *s) {
    if (!is_empty(s)) {
        s->top--;
    }
}

ll peek(my_stack *s) {
    return s->arr[s->top];
}

int level(int op_type) {
    switch (op_type) {
        case TK_ADD:
        case TK_MINUS:
            return 4;
        case TK_MUL:
        case TK_DIV:
            return 5;
        default: return 0;
    }
}

void eval(my_stack *num, my_stack *op) {
    ll a = peek(num); pop(num);
    ll b = peek(num); pop(num);
    ll o = peek(op);  pop(op);

    ll res = 0;
    switch (o) {
        case TK_ADD:    res = b + a; break;
        case TK_MINUS:  res = b - a; break;
        case TK_MUL:    res = b * a; break;
        case TK_DIV:    res = b / a; break;
        default: panic("bad opereator");
    }
    push(num, res);
}

word_t expr(char *e, bool *success) {
    nr_token = 0;
    if (make_token(e) != 0) {
        *success = false;
        return 0;
    }

    my_stack num = { .top = -1 };
    my_stack op = { .top = -1 };

    for (int i = 0; i < nr_token; i++) {
        int type = tokens[i].type;

        if (type == TK_DEC) {
            push(&num, atoll(tokens[i].str));
        } else if (type == TK_LPAREN ) {
            push(&op, TK_LPAREN);
        } else if (type == TK_RPAREN) {
            while (!is_empty(&op) && peek(&op) != TK_LPAREN) {
                eval(&num, &op);
            }
            if (is_empty(&op)) panic("mismatched parenthesis!\n");
            pop(&op);
        } else if (type >= TK_ADD && type <= TK_DIV) {
            while (!is_empty(&op) && peek(&op) !=  TK_LPAREN && level(peek(&op)) >= level(type)) {
                eval(&num, &op);
            }
            push(&op, type);
        }
    }

    while (!is_empty(&op)) {
        if (peek(&op) == TK_LPAREN) panic("Mismatched parenthesis!\n");
        eval(&num, &op);
    }

    *success = true;
    return (word_t)peek(&num);
}
// #define MAX_TOKENS 256

// enum {
//     TK_ADD, TK_MINUS, TK_MUL, TK_DIV,
//     TK_LPAREN, TK_RPAREN, TK_NOTYPE, TK_DEC,
// };

// typedef struct {
//     int type;
//     char str[32];
// } Token;

// Token tokens[MAX_TOKENS];
// int nr_token = 0;

// struct rule {
//     const char *regex;
//     int token_type;
// } rules[] = {
//     {"[0-9]+", TK_DEC},
//     {"\\+", TK_ADD},
//     {"\\-", TK_MINUS},
//     {"\\*", TK_MUL},
//     {"/", TK_DIV},
//     {"\\(", TK_LPAREN},
//     {"\\)", TK_RPAREN},
//     {"[ \t\n]+", TK_NOTYPE},
// };

// #define ARRLEN(arr) (sizeof(arr) / sizeof(arr[0]))
// #define NR_REGEX (ARRLEN(rules))
// static regex_t re[NR_REGEX];

// void compile_regex(void) {
//     for (int i = 0; i < NR_REGEX; i++) {
//         int ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
//         if (ret != 0) {
//             char buf[128];
//             regerror(ret, &re[i], buf, sizeof(buf));
//             fprintf(stderr, "regex compile failed: %s\n", buf);
//             exit(1);
//         }
//     }
// }

// int make_token(char *input) {
//     int offset = 0;
//     nr_token = 0;

//     while (input[offset] != '\0') {
//         bool matched = false;
//         for (int i = 0; i < NR_REGEX; i++) {
//             regmatch_t pmatch;
//             if (regexec(&re[i], input + offset, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
//                 matched = true;
//                 int len = pmatch.rm_eo - pmatch.rm_so;
//                 char *start = input + offset;

//                 if (rules[i].token_type == TK_NOTYPE) {
//                     offset += len;
//                     break;
//                 }

//                 if (nr_token >= MAX_TOKENS) return -1;

//                 tokens[nr_token].type = rules[i].token_type;
//                 if (rules[i].token_type == TK_DEC) {
//                     if (len >= 32) return -1;
//                     strncpy(tokens[nr_token].str, start, len);
//                     tokens[nr_token].str[len] = '\0';
//                 } else {
//                     strcpy(tokens[nr_token].str, start);
//                 }
//                 nr_token++;
//                 offset += len;
//                 break;
//             }
//         }
//         if (!matched) return -1;
//     }
//     return 0;
// }

// void print_tokens(void) {
//     printf("Tokens (%d total):\n", nr_token);
//     for (int i = 0; i < nr_token; i++) {
//         const char *name = "UNKNOWN";
//         switch (tokens[i].type) {
//             case TK_DEC:    name = "DEC";    break;
//             case TK_ADD:    name = "ADD";    break;
//             case TK_MINUS:  name = "MINUS";  break;
//             case TK_MUL:    name = "MUL";    break;
//             case TK_DIV:    name = "DIV";    break;
//             case TK_LPAREN: name = "LPAREN"; break;
//             case TK_RPAREN: name = "RPAREN"; break;
//         }
//         printf("  [%02d] %s '%s'\n", i, name, tokens[i].str);
//     }
// }

// #define ll long long
// typedef struct stack {
//     ll arr[32];
//     int top;
// } my_stack;

// bool is_empty(my_stack *s) { return s->top == -1; }
// void push(my_stack *s, ll val) { s->arr[++(s->top)] = val; }
// void pop(my_stack *s) { if (!is_empty(s)) s->top--; }
// ll peek(my_stack *s) { return s->arr[s->top]; }

// int level(int op_type) {
//     switch (op_type) {
//         case TK_ADD: case TK_MINUS: return 1;
//         case TK_MUL: case TK_DIV:   return 2;
//         default: return 0;
//     }
// }

// void eval(my_stack *num, my_stack *op) {
//     ll a = peek(num); pop(num);
//     ll b = peek(num); pop(num);
//     ll o = peek(op);  pop(op);

//     ll res;
//     switch (o) {
//         case TK_ADD:  res = b + a; break;
//         case TK_MINUS:res = b - a; break;
//         case TK_MUL:  res = b * a; break;
//         case TK_DIV:  res = b / a; break;
//         default: panic("bad operator");
//     }
//     push(num, res);
// }

// word_t expr(char *e, bool *success) {
//     nr_token = 0;
//     if (make_token(e) != 0) {
//         *success = false;
//         return 0;
//     }

//     my_stack num = { .top = -1 };
//     my_stack op  = { .top = -1 };

//     for (int i = 0; i < nr_token; i++) {
//         int type = tokens[i].type;

//         if (type == TK_DEC) {
//             push(&num, atoll(tokens[i].str));
//         }
//         else if (type == TK_LPAREN) {
//             push(&op, TK_LPAREN);
//         }
//         else if (type == TK_RPAREN) {
//             while (!is_empty(&op) && peek(&op) != TK_LPAREN) {
//                 eval(&num, &op);
//             }
//             if (is_empty(&op)) panic("mismatched (");
//             pop(&op);
//         }
//         else if (type >= TK_ADD && type <= TK_DIV) {
//             while (!is_empty(&op) && peek(&op) != TK_LPAREN &&
//                    level(peek(&op)) >= level(type)) {
//                 eval(&num, &op);
//             }
//             push(&op, type);
//         }
//     }

//     while (!is_empty(&op)) {
//         if (peek(&op) == TK_LPAREN) panic("mismatched )");
//         eval(&num, &op);
//     }

//     *success = true;
//     return (word_t)peek(&num);
// }

// === 主函数：完整测试 ===
int main(void) {
    compile_regex();

    struct {
        char *expr;
        word_t expected;
    } tests[] = {
        {"1 + 2 * 3",        7},
        {"10 / 2 + 3",       8},
        {"(1 + 2) * 3",      9},
        {"100 - 20 * 3",    40},
        {"2 * (3 + 4) / 7",  2},
        {"5",                5},
        {"0",                0},
    };

    int total = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    printf("=== 表达式求值测试开始 ===\n\n");

    for (int i = 0; i < total; i++) {
        char *e = tests[i].expr;
        word_t expected = tests[i].expected;
        bool ok = false;

        printf("测试 %d: \"%s\"\n", i + 1, e);
        word_t res = expr(e, &ok);
        print_tokens();

        if (ok && res == expected) {
            printf("结果: %lu [正确]\n\n", (unsigned long)res);
            passed++;
        } else {
            printf("结果: %lu [错误] 期望: %lu\n\n",
                   (unsigned long)res, (unsigned long)expected);
        }
    }

    printf("=== %d/%d 通过 ===\n", passed, total);
    return (passed == total) ? 0 : 1;
}