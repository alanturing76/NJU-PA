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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <stdbool.h>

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

// Target : I neee the tokens using for the next expression evaluation
Token tokens[MAX_TOKENS];
int nr_token = 0;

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

#ifndef ARRLEN
#define ARRLEN(arr) (sizeof(arr) / sizeof(arr[0]))
#endif

#define NR_REGEX (ARRLEN(rules))
regex_t re[NR_REGEX];

void compile_regex() {
    for (int i = 0; i < NR_REGEX; i++) {
        regcomp(&re[i], rules[i].regex, REG_EXTENDED);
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
                int substr_len = pmatch.rm_eo - pmatch.rm_so;
                char *match_start = input + offset;
                offset += substr_len;
                // Skip spaces
                if (rules[i].token_type == TK_NOTYPE) {
                    offset += substr_len;
                    break;
                }

                // Boader check
                if (nr_token >= MAX_TOKENS) {
                    printf("Error: Too many tokens!\n");
                    return -1;
                }

                // Populating the rules
                switch (rules[i].token_type) {
                    case TK_ADD:
                        tokens[nr_token].type = TK_ADD;
                        strcpy(tokens[nr_token].str, "+");
                        break;
                    case TK_MINUS:
                        tokens[nr_token].type = TK_MINUS;
                        strcpy(tokens[nr_token].str, "-");
                        break;
                    case TK_MUL:
                        tokens[nr_token].type = TK_MUL;
                        strcpy(tokens[nr_token].str, "*");
                        break;
                    case TK_DIV:
                        tokens[nr_token].type = TK_DIV;
                        strcpy(tokens[nr_token].str, "/");
                        break;
                    case TK_LPAREN:
                        tokens[nr_token].type = TK_LPAREN;
                        strcpy(tokens[nr_token].str, "(");
                        break;
                    case TK_RPAREN:
                        tokens[nr_token].type = TK_RPAREN;
                        strcpy(tokens[nr_token].str, ")");
                        break;
                    case TK_DEC:
                        if (substr_len >= 32) {
                            printf("Error: Number too long at position %d\n", offset);
                            return -1;
                        }
                        tokens[nr_token].type = TK_DEC;
                        strncpy(tokens[nr_token].str, match_start, substr_len);
                        tokens[nr_token].str[substr_len] = '\0';
                        break;
                    default:
                        continue;
                }
                nr_token++;
                offset += substr_len;
                break;
            }
        }
        if (matched != true) {
        printf("No Match at position %d\n", offset);
        return -1;
        }
    }

    return 0;
}


void print_tokens() {
    printf("Tokens (%d total):\n", nr_token);
    for (int i = 0; i < nr_token; i++) {
        const char *type_name;
        switch (tokens[i].type) {
            case TK_DEC:    type_name = "DEC"; break;
            case TK_ADD:    type_name = "ADD"; break;
            case TK_MINUS:  type_name = "MINUS"; break;
            case TK_MUL:    type_name = "MUL"; break;
            case TK_DIV:    type_name = "DIV"; break;
            case TK_LPAREN: type_name = "LPAREN"; break;
            case TK_RPAREN: type_name = "RPAREN"; break;
            default:        type_name = "UNKNOWN"; break;
        }
        printf("  [%02d] type = %d (%s), str = '%s'\n",
               i, tokens[i].type, type_name, tokens[i].str);
    }
}

int main() {
    compile_regex();

    char input[128];
    printf("input expression: ");
    fgets(input, sizeof(input), stdin);

  
    input[strcspn(input, "\n")] = '\0';


    printf("Parsing: \"%s\"\n", input);
    if (make_token(input) == 0) {
        print_tokens();
    } else {
        printf("Tokenization failed.\n");
    }


    for (int i = 0; i < NR_REGEX; i++) {
        regfree(&re[i]);
    }

    return 0;
}


word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }

  /* TODO: Insert codes to evaluate the expression. */
  TODO();

  return 0;
}
