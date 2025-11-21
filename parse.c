

// parsing engine for lisp interpreter
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "print.h"
#include "lisp.h"
#include "parse.h"

// tokenizer state (declared here so peek_token can use them)
static const char *tok_input = NULL;
static size_t tok_pos = 0;

// Parser functions
sexpr *parse_expr(void);
sexpr *sexp(const char *s);

void tokenize_init(const char *input)
{
    tok_input = input ? input : "";
    tok_pos = 0;
}

char *next_token(void)
{
    if (!tok_input)
        return NULL;
    // skip whitespace and comments starting with ';' to end of line
    for (;;)
    {
        while (tok_input[tok_pos] && isspace((unsigned char)tok_input[tok_pos]))
            tok_pos++;
        if (!tok_input[tok_pos])
            return NULL;
        if (tok_input[tok_pos] == ';')
        {
            // skip to end of line or end of input
            while (tok_input[tok_pos] && tok_input[tok_pos] != '\n')
                tok_pos++;
            // if at newline, skip it and continue skipping whitespace/comments
            if (tok_input[tok_pos] == '\n')
                tok_pos++;
            continue; // re-run whitespace/comment skipping
        }
        break;
    }
    if (tok_input[tok_pos] == '\0')
        return NULL;

    char c = tok_input[tok_pos];
    if (c == '(' || c == ')' || c == '\'' || c == '.')
    {
        tok_pos++;
        char tmp[2] = {c, '\0'};
        return strdup(tmp);
    }
    if (c == '"')
    {
        // parse string
        tok_pos++; // skip opening quote
        char buf[1024];
        size_t bi = 0;
        while (tok_input[tok_pos] && tok_input[tok_pos] != '"')
        {
            if (tok_input[tok_pos] == '\\' && tok_input[tok_pos + 1])
            {
                // escape handling
                tok_pos++;
                char esc = tok_input[tok_pos++];
                if (esc == 'n')
                    buf[bi++] = '\n';
                else if (esc == 't')
                    buf[bi++] = '\t';
                else
                    buf[bi++] = esc;
            }
            else
            {
                buf[bi++] = tok_input[tok_pos++];
            }
            if (bi + 1 >= sizeof(buf))
                break;
        }
        if (tok_input[tok_pos] == '"')
            tok_pos++; // skip closing quote
        buf[bi] = '\0';
        // return with surrounding quotes so parser can detect string tokens
        size_t tlen = bi + 3; // two quotes + null
        char *tok = malloc(tlen);
        if (!tok)
        {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        tok[0] = '"';
        memcpy(tok + 1, buf, bi + 1); // include terminating null
        tok[bi + 1] = '"';
        tok[bi + 2] = '\0';
        return tok;
    }
    // symbol or number
    size_t start = tok_pos;
    while (tok_input[tok_pos] && !isspace((unsigned char)tok_input[tok_pos]) && tok_input[tok_pos] != '(' && tok_input[tok_pos] != ')' && tok_input[tok_pos] != '\'')
        tok_pos++;
    size_t len = tok_pos - start;
    char *tok = malloc(len + 1);
    if (!tok)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    memcpy(tok, tok_input + start, len);
    tok[len] = '\0';
    return tok;
}

// peek token: returns strdup of next token but does not advance tokenizer
char *peek_token(void)
{
    if (!tok_input)
        return NULL;
    size_t saved = tok_pos;
    char *t = next_token();
    if (!t)
        return NULL;
    char *ret = strdup(t);
    free(t);
    tok_pos = saved;
    return ret;
}

// parser
sexpr *parse_expr(void)
{
    char *tok = next_token();
    if (!tok)
        return NULL;

    // parenthesis - list
    if (strcmp(tok, "(") == 0)
    {
        free(tok);
        // build list
        sexpr *head = NULL;
        sexpr *tail = NULL;
        while (1)
        {
            char *p = peek_token();
            if (!p)
            {
                fprintf(stderr, "parse error: unexpected EOF in list\n");
                return NULL;
            }
            if (strcmp(p, ")") == 0)
            {
                free(p);
                next_token(); // consume )
                break;
            }
            if (strcmp(p, ".") == 0)
            {
                // dotted pair
                free(p);
                next_token(); // consume dot
                sexpr *cdrExpr = parse_expr();
                char *close = next_token();
                if (!close || strcmp(close, ")") != 0)
                {
                    fprintf(stderr, "parse error: expected ) after dotted pair\n");
                    free(close);
                    return NULL;
                }
                free(close);
                if (!head)
                {
                    // ( . X) is invalid, but handle as (cdrExpr)
                    return cons(cdrExpr, make_nil());
                }
                tail->v.cons.cdr = cdrExpr;
                break;
            }
            // parse next element
            sexpr *elem = parse_expr();
            if (!elem)
                return NULL;
            if (!head)
            {
                head = cons(elem, make_nil());
                tail = head;
            }
            else
            {
                tail->v.cons.cdr = cons(elem, make_nil());
                tail = tail->v.cons.cdr;
            }
        }
        return head ? head : make_nil();
    }

    // quote shorthand '
    if (strcmp(tok, "'") == 0)
    {
        free(tok);
        sexpr *expr = parse_expr();
        if (!expr)
            return NULL;
        return cons(make_symbol("quote"), cons(expr, make_nil()));
    }

    // string token: we return quoted strings with surrounding quotes from tokenizer
    if (tok[0] == '"')
    {
        // remove surrounding quotes
        size_t len = strlen(tok);
        if (len >= 2 && tok[len - 1] == '"')
        {
            tok[len - 1] = '\0';
            char *inner = tok + 1;
            sexpr *s = make_string(inner);
            free(tok);
            return s;
        }
    }

    // number? try integer first
    char *endptr = NULL;
    errno = 0;
    long li = strtol(tok, &endptr, 10);
    if (endptr && *endptr == '\0' && errno == 0)
    {
        free(tok);
        return make_long(li);
    }
    errno = 0;
    char *endptr2 = NULL;
    double dv = strtod(tok, &endptr2);
    if (endptr2 && *endptr2 == '\0' && errno == 0)
    {
        free(tok);
        return make_double(dv);
    }

    // otherwise symbol
    sexpr *sym = make_symbol(tok);
    free(tok);
    return sym;
}

// main sexp constructor
sexpr *sexp(const char *s)
{
    if (!s)
    {
        return make_nil();
    }

    while (isspace((unsigned char)*s))
    {
        s++;
    }
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
    {
        len--;
    }
    if (len == 0)
    {
        return make_nil();
    }

    char *buf = malloc(len + 1);
    if (!buf)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    memcpy(buf, s, len);
    buf[len] = '\0';

    if (buf[0] == '(')
    {
        tokenize_init(buf);
        sexpr *e = parse_expr();
        free(buf);
        return e;
    }

    if (buf[0] == '\'')
    {
        sexpr *inner = sexp(buf + 1);
        free(buf);
        return cons(make_symbol("quote"), cons(inner, make_nil()));
    }

    if (buf[0] == '"' && len >= 2 && buf[len - 1] == '"')
    {
        buf[len - 1] = '\0';
        sexpr *str = make_string(buf + 1);
        free(buf);
        return str;
    }
    // try integer
    char *endptr = NULL;
    errno = 0;
    long li = strtol(buf, &endptr, 10);
    if (endptr && *endptr == '\0' && errno == 0)
    {
        free(buf);
        return make_long(li);
    }
    // try double
    errno = 0;
    char *endptr2 = NULL;
    double dv = strtod(buf, &endptr2);
    if (endptr2 && *endptr2 == '\0' && errno == 0)
    {
        free(buf);
        return make_double(dv);
    }

    // otherwise symbol
    sexpr *sym = make_symbol(buf);
    free(buf);
    return sym;
}
