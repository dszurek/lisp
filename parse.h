#ifndef PARSE_H
#define PARSE_H

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lisp.h"

void tokenize_init(const char *input);
char *next_token(void);
char *peek_token(void);

sexpr *parse_expr(void);
sexpr *sexp(const char *s);

#endif