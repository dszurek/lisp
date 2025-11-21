/*
Lisp Interpreter
Daniel Szurek
CS 503

Compile: cc -std=c11 -Wall -Wextra -o main main.c lisp.c parse.c print.c
Run: ./main [optional filename]

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <stdbool.h>
#include "print.h"
#include "parse.h"
#include "lisp.h"

// functionality for reading from file
void fileRead(char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    Env *root = malloc(sizeof(Env));
    root->symbols = make_nil();
    root->values = make_nil();
    root->parent = NULL;

    int paren_count = 0;
    char buffer[4096] = {0};
    buffer[0] = '\0';

    while (1)
    {
        bool eof = false;
        do
        {
            char line[1024];
            if (!fgets(line, sizeof(line), file))
            {
                eof = true;
                break;
            }
            strcat(buffer, line);
            for (char *p = line; *p; ++p)
            {
                if (*p == '(')
                    ++paren_count;
                else if (*p == ')')
                    --paren_count;
            }
        } while (paren_count > 0);

        // if eof is hit and nothing in buffer, exit
        if (eof && buffer[0] == '\0')
        {
            break;
        }

        tokenize_init(buffer);
        sexpr *expr = parse_expr();
        if (!expr)
        {
            // if parsing failed and eof hit, exit; otherwise continue
            if (eof)
                break;
            buffer[0] = '\0';
            paren_count = 0;
            continue;
        }
        sexpr *res = evaluate(expr, root);
        if (!res)
        {
            buffer[0] = '\0';
            paren_count = 0;
            continue;
        }
        print_lisp(res);
        printf("\n");

        buffer[0] = '\0';
        paren_count = 0;
    }
    fclose(file);
}

// functionality for REPL
void repl()
{
    Env *root = malloc(sizeof(Env));
    root->symbols = make_nil();
    root->values = make_nil();
    root->parent = NULL;

    // parenthesis tracking for multi-line input
    int paren_count = 0;
    char buffer[4096] = {0};
    buffer[0] = '\0';

    while (1)
    {
        do
        {
            printf("> ");
            char line[1024];
            if (!fgets(line, sizeof(line), stdin))
            {
                break;
            }
            strcat(buffer, line);
            for (char *p = line; *p; ++p)
            {
                if (*p == '(')
                    ++paren_count;
                else if (*p == ')')
                    --paren_count;
            }
        } while (paren_count > 0);

        tokenize_init(buffer);
        sexpr *expr = parse_expr();
        if (!expr)
        {
            buffer[0] = '\0';
            paren_count = 0;
            continue;
        }
        sexpr *res = evaluate(expr, root);
        if (!res)
        {
            buffer[0] = '\0';
            paren_count = 0;
            continue;
        }
        print_lisp(res);
        printf("\n");

        buffer[0] = '\0';
        paren_count = 0;
    }
}

int main(int argc, char *argv[])
{
    // if no args, repl, otherwise, open file
    if (argc == 1)
    {
        repl();
    }

    else
    {
        fileRead(argv[1]);
    }
}
