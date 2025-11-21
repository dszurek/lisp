#ifndef LISP_H
#define LISP_H

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <stdio.h>
/*
-------DATA STRUCTURES-------
*/
// sprint 1
// s-expression types
typedef enum
{
    T_NIL,
    T_DOUBLE,
    T_LONG,
    T_STRING,
    T_SYMBOL,
    T_CONS,
    T_FUNCTION
} LType;

// s-expression structure
typedef struct sexpr
{
    LType type;
    union
    {
        double d;
        long l;
        char *sym;
        char *str;
        struct
        {
            struct sexpr *car;
            struct sexpr *cdr;
        } cons;
        struct
        {
            struct Env *env;
            struct sexpr *name;
            struct sexpr *params;
            struct sexpr *body;
        } func;
    } v;

} sexpr;

// environment structure
typedef struct Env
{
    sexpr *symbols;     // list of symbol objects (variable names)
    sexpr *values;      // list of correspnding values
    struct Env *parent; // parent environment
} Env;

// data structures and data constructor functions
sexpr *make_nil(void);
sexpr *make_double(double x);
sexpr *make_long(long x);
sexpr *make_string(const char *s);
sexpr *make_symbol(const char *s);
sexpr *make_function(Env *env, sexpr *name, sexpr *params, sexpr *body);
sexpr *cons(sexpr *car, sexpr *cdr);
sexpr *car(sexpr *p);
sexpr *cdr(sexpr *p);

// type checkers
bool is_nil(sexpr *p);
bool is_symbol(sexpr *p);
bool is_number(sexpr *p);
bool is_string(sexpr *p);
bool is_list(sexpr *p);
bool sexp_to_bool(sexpr *p);
bool is_true(sexpr *p);

// arithmetic functions
sexpr *add(sexpr *args, Env *env);
sexpr *multiply(sexpr *args, Env *env);
sexpr *subtract(sexpr *args, Env *env);
sexpr *divide(sexpr *args, Env *env);
sexpr *modulus(sexpr *args, Env *env);

sexpr *less_than(sexpr *args, Env *env);
sexpr *greater_than(sexpr *args, Env *env);
sexpr *equal(sexpr *args, Env *env);
sexpr *less_than_equal(sexpr *args, Env *env);
sexpr *greater_than_equal(sexpr *args, Env *env);
sexpr *not_equal(sexpr *args, Env *env);

// logical functions
sexpr * and (sexpr * args, Env *env);
sexpr * or (sexpr * args, Env *env);
sexpr *if_lisp(sexpr *args, Env *env);
sexpr *cond(sexpr *args, Env *env);

// environment functions
sexpr *env_lookup(Env *env, const char *name);
sexpr *evaluate(sexpr *expr, Env *env);
void set(Env *env, sexpr *symbol, sexpr *value);
Env *env_create_child(Env *parent);

#endif